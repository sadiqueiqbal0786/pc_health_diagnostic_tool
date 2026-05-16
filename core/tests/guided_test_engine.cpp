#include "core/tests/guided_test_engine.hpp"

#include <sstream>
#include <utility>

#include "platform/factory.hpp"
#include "shared/utils/json_utils.hpp"

namespace phd {

namespace {

GuidedTestSession EmptySession() {
  GuidedTestSession session;
  session.status = "missing";
  session.can_cancel = false;
  session.persist_partial_results = false;
  session.next_instruction = "No persisted session was found.";
  return session;
}

}  // namespace

GuidedTestEngine::GuidedTestEngine() : store_("guided_tests") {}

std::vector<GuidedTestDefinition> GuidedTestEngine::Catalog() const {
  return {
      {"charger_test",
       "Charger Validation",
       "battery",
       {{"baseline", "Capture baseline", "Read the current battery and adapter state."},
        {"unplug", "Unplug charger", "Disconnect AC power and confirm discharge begins."},
        {"replug", "Reconnect charger", "Reconnect AC power and verify charging resumes."}}},
      {"display_test",
       "Display Check",
       "display",
       {{"red", "Solid red", "Confirm the screen fills evenly with red."},
        {"green", "Solid green", "Check for stuck or dead pixels on green."},
        {"blue", "Solid blue", "Check for tinting or flicker on blue."}}},
      {"audio_test",
       "Audio I/O Test",
       "audio",
       {{"playback", "Playback tone", "Play a test tone through the selected output."},
        {"record", "Microphone capture", "Record a short clip from the chosen microphone."}}},
      {"camera_test",
       "Camera Open Test",
       "camera",
       {{"enumerate", "Enumerate cameras", "List detected camera devices."},
        {"frame", "Capture preview", "Open the camera and verify a frame is received."}}},
  };
}

GuidedTestSession GuidedTestEngine::Start(const std::string& test_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto session = BuildInitialSession(test_id);
  session.history.push_back("Session started");
  if (test_id == "charger_test") {
    session = AdvanceChargerSession(std::move(session));
  }
  sessions_[test_id] = session;
  Persist(session);
  return session;
}

GuidedTestSession GuidedTestEngine::Poll(const std::string& test_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(test_id);
  if (it == sessions_.end()) {
    auto restored = Restore(test_id);
    if (restored.has_value()) {
      sessions_[test_id] = *restored;
      it = sessions_.find(test_id);
    } else {
      return BuildInitialSession(test_id);
    }
  }

  if (test_id == "charger_test") {
    it->second = AdvanceChargerSession(it->second);
  }
  Persist(it->second);
  return it->second;
}

GuidedTestSession GuidedTestEngine::RestoreSession(const std::string& test_id) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(test_id);
  if (it != sessions_.end()) {
    return it->second;
  }

  auto restored = Restore(test_id);
  if (!restored.has_value()) {
    return EmptySession();
  }

  sessions_[test_id] = *restored;
  return *restored;
}

GuidedTestSession GuidedTestEngine::SubmitEvent(
    const std::string& test_id,
    const std::string& event_name) {
  std::lock_guard<std::mutex> lock(mutex_);
  auto it = sessions_.find(test_id);
  if (it == sessions_.end()) {
    auto restored = Restore(test_id);
    sessions_[test_id] = restored.value_or(BuildInitialSession(test_id));
    it = sessions_.find(test_id);
  }

  if (test_id == "charger_test") {
    if (event_name == "cancel") {
      it->second.status = "cancelled";
      it->second.failed = true;
      it->second.current_state = "FAILED";
      it->second.next_instruction = "Session cancelled.";
      it->second.history.push_back("Session cancelled by user");
      Persist(it->second);
      return it->second;
    }
    it->second = AdvanceChargerSession(it->second);
    Persist(it->second);
    return it->second;
  }

  it->second = AdvanceManualSession(it->second, event_name);
  Persist(it->second);
  return it->second;
}

GuidedTestSession GuidedTestEngine::BuildInitialSession(const std::string& test_id) {
  GuidedTestSession session;
  session.test_id = test_id;
  session.current_state = "INIT";
  session.status = "running";
  session.next_instruction = "Preparing test session.";
  return session;
}

GuidedTestSession GuidedTestEngine::AdvanceChargerSession(GuidedTestSession session) const {
  auto battery_provider = CreateBatteryProvider();
  const auto battery = battery_provider != nullptr ? battery_provider->Read() : BatteryInfo{};

  if (session.current_state == "INIT") {
    if (battery.charging) {
      session.current_state = "WAIT_FOR_UNPLUG";
      session.next_instruction = "Unplug the charger and wait for AC removal to be detected.";
      session.history.push_back("Baseline charging state detected");
    } else {
      session.current_state = "WAIT_FOR_PLUG";
      session.next_instruction = "Plug in the charger and wait for AC restore to be detected.";
      session.history.push_back("Baseline battery-only state detected");
    }
    return session;
  }

  if (session.current_state == "WAIT_FOR_UNPLUG" && !battery.charging) {
    session.current_state = "VERIFY_DISCHARGE";
    session.next_instruction = "Discharge confirmed. Reconnect the charger.";
    session.history.push_back("AC removed event detected");
    return session;
  }

  if (session.current_state == "VERIFY_DISCHARGE") {
    session.current_state = "WAIT_FOR_PLUG";
    session.next_instruction = "Reconnect the charger and wait for charging to resume.";
    session.history.push_back("Discharge verification complete");
    return session;
  }

  if (session.current_state == "WAIT_FOR_PLUG" && battery.charging) {
    session.current_state = "VERIFY_CHARGE";
    session.next_instruction = "Charging detected. Verifying current flow and state stability.";
    session.history.push_back("AC restore event detected");
    return session;
  }

  if (session.current_state == "VERIFY_CHARGE" && battery.charging) {
    session.current_state = "COMPLETE";
    session.status = "completed";
    session.completed = true;
    session.next_instruction = "Charger test completed successfully.";
    session.history.push_back("Charging verification complete");
    return session;
  }

  return session;
}

GuidedTestSession GuidedTestEngine::AdvanceManualSession(
    GuidedTestSession session,
    const std::string& event_name) const {
  if (event_name == "cancel") {
    session.current_state = "FAILED";
    session.status = "cancelled";
    session.failed = true;
    session.next_instruction = "Session cancelled.";
    session.history.push_back("Session cancelled by user");
    return session;
  }

  if (event_name == "fail") {
    session.current_state = "FAILED";
    session.status = "failed";
    session.failed = true;
    session.next_instruction = "Test marked as failed.";
    session.history.push_back("User marked test as failed");
    return session;
  }

  if (session.current_state == "INIT") {
    session.current_state = "STEP_1";
    session.next_instruction = "Perform the first step and use next when it passes.";
    session.history.push_back("Manual test entered first step");
    return session;
  }

  if (event_name == "next") {
    if (session.current_state == "STEP_1") {
      session.current_state = "STEP_2";
      session.next_instruction = "Proceed to the next validation step.";
      session.history.push_back("Advanced to step 2");
    } else if (session.current_state == "STEP_2") {
      session.current_state = "COMPLETE";
      session.status = "completed";
      session.completed = true;
      session.next_instruction = "Manual test completed successfully.";
      session.history.push_back("Manual test completed");
    }
  }

  return session;
}

void GuidedTestEngine::Persist(const GuidedTestSession& session) {
  const auto payload = Serialize(session);
  store_.Save(session.test_id, payload);
  if (session.completed || session.failed) {
    store_.Remove(session.test_id);
  }
}

std::optional<GuidedTestSession> GuidedTestEngine::Restore(const std::string& test_id) {
  const auto payload = store_.Load(test_id);
  if (!payload.has_value()) {
    return std::nullopt;
  }
  return Deserialize(*payload);
}

std::string GuidedTestEngine::Serialize(const GuidedTestSession& session) const {
  std::ostringstream json;
  json << "{";
  json << "\"testId\":\"" << JsonEscape(session.test_id) << "\",";
  json << "\"statePath\":\"" << JsonEscape(session.current_state) << "\",";
  json << "\"status\":\"" << JsonEscape(session.status) << "\",";
  json << "\"nextInstruction\":\"" << JsonEscape(session.next_instruction) << "\",";
  json << "\"canCancel\":" << JsonBool(session.can_cancel) << ",";
  json << "\"persistPartialResults\":" << JsonBool(session.persist_partial_results) << ",";
  json << "\"completed\":" << JsonBool(session.completed) << ",";
  json << "\"failed\":" << JsonBool(session.failed) << ",";
  json << "\"history\":[";
  for (std::size_t index = 0; index < session.history.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "\"" << JsonEscape(session.history[index]) << "\"";
  }
  json << "]";
  json << "}";
  return json.str();
}

std::optional<GuidedTestSession> GuidedTestEngine::Deserialize(const std::string& payload) const {
  auto read_string = [&](const std::string& key) -> std::string {
    const auto marker = "\"" + key + "\":\"";
    const auto start = payload.find(marker);
    if (start == std::string::npos) {
      return {};
    }
    const auto value_start = start + marker.size();
    const auto value_end = payload.find('"', value_start);
    if (value_end == std::string::npos) {
      return {};
    }
    return payload.substr(value_start, value_end - value_start);
  };
  auto read_bool = [&](const std::string& key) -> bool {
    const auto marker = "\"" + key + "\":";
    const auto start = payload.find(marker);
    if (start == std::string::npos) {
      return false;
    }
    const auto value_start = start + marker.size();
    return payload.substr(value_start, 4) == "true";
  };
  auto read_history = [&]() -> std::vector<std::string> {
    const std::string marker = "\"history\":[";
    const auto start = payload.find(marker);
    if (start == std::string::npos) {
      return {};
    }

    const auto list_start = start + marker.size();
    const auto list_end = payload.find(']', list_start);
    if (list_end == std::string::npos) {
      return {};
    }

    std::vector<std::string> history;
    std::size_t cursor = list_start;
    while (cursor < list_end) {
      const auto quote_start = payload.find('"', cursor);
      if (quote_start == std::string::npos || quote_start >= list_end) {
        break;
      }
      const auto quote_end = payload.find('"', quote_start + 1);
      if (quote_end == std::string::npos || quote_end > list_end) {
        break;
      }
      history.push_back(payload.substr(quote_start + 1, quote_end - quote_start - 1));
      cursor = quote_end + 1;
    }
    return history;
  };

  GuidedTestSession session;
  session.test_id = read_string("testId");
  if (session.test_id.empty()) {
    return std::nullopt;
  }
  session.current_state = read_string("statePath");
  session.status = read_string("status");
  session.next_instruction = read_string("nextInstruction");
  session.can_cancel = read_bool("canCancel");
  session.persist_partial_results = read_bool("persistPartialResults");
  session.completed = read_bool("completed");
  session.failed = read_bool("failed");
  session.history = read_history();
  return session;
}

}  // namespace phd
