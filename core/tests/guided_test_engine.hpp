#pragma once

#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "shared/utils/session_store.hpp"

namespace phd {

struct GuidedTestStep {
  std::string id;
  std::string title;
  std::string instruction;
};

struct GuidedTestDefinition {
  std::string id;
  std::string title;
  std::string category;
  std::vector<GuidedTestStep> steps;
};

struct GuidedTestSession {
  std::string test_id;
  std::string current_state;
  std::string status;
  std::string next_instruction;
  std::vector<std::string> history;
  bool can_cancel = true;
  bool persist_partial_results = true;
  bool completed = false;
  bool failed = false;
};

class GuidedTestEngine {
 public:
  GuidedTestEngine();
  std::vector<GuidedTestDefinition> Catalog() const;
  GuidedTestSession Start(const std::string& test_id);
  GuidedTestSession Poll(const std::string& test_id);
  GuidedTestSession RestoreSession(const std::string& test_id);
  GuidedTestSession SubmitEvent(const std::string& test_id, const std::string& event_name);

 private:
  GuidedTestSession BuildInitialSession(const std::string& test_id);
  GuidedTestSession AdvanceChargerSession(GuidedTestSession session) const;
  GuidedTestSession AdvanceManualSession(GuidedTestSession session, const std::string& event_name) const;
  void Persist(const GuidedTestSession& session);
  std::optional<GuidedTestSession> Restore(const std::string& test_id);
  std::string Serialize(const GuidedTestSession& session) const;
  std::optional<GuidedTestSession> Deserialize(const std::string& payload) const;

  std::mutex mutex_;
  std::unordered_map<std::string, GuidedTestSession> sessions_;
  SessionStore store_;
};

}  // namespace phd
