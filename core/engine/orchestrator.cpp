#include "core/engine/orchestrator.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

#include "core/engine/event_bus.hpp"
#include "core/engine/scheduler.hpp"
#include "core/modules/audio/audio_module.hpp"
#include "core/modules/battery/battery_module.hpp"
#include "core/modules/camera/camera_module.hpp"
#include "core/modules/cpu/cpu_module.hpp"
#include "core/modules/display/display_module.hpp"
#include "core/modules/drivers/driver_module.hpp"
#include "core/modules/gpu/gpu_module.hpp"
#include "core/modules/input/input_module.hpp"
#include "core/modules/memory/memory_module.hpp"
#include "core/modules/network/network_module.hpp"
#include "core/modules/storage/storage_module.hpp"
#include "core/modules/thermal/thermal_module.hpp"
#include "core/rules/battery_rules.hpp"
#include "core/rules/score_engine.hpp"
#include "core/rules/storage_rules.hpp"
#include "core/rules/system_rules.hpp"
#include "core/rules/thermal_rules.hpp"
#include "core/tests/guided_test_engine.hpp"
#include "platform/factory.hpp"
#include "shared/utils/json_utils.hpp"
#include "shared/utils/logging.hpp"
 
namespace {

std::string TimestampUtc() {
  const auto now = std::chrono::system_clock::now();
  const auto time = std::chrono::system_clock::to_time_t(now);
  std::tm tm_value{};
#if defined(_WIN32)
  gmtime_s(&tm_value, &time);
#else
  gmtime_r(&time, &tm_value);
#endif

  std::ostringstream stream;
  stream << std::put_time(&tm_value, "%Y-%m-%dT%H:%M:%SZ");
  return stream.str();
}

}  // namespace

namespace phd {

namespace {

std::string GuidedTestSessionToJson(const GuidedTestSession& session) {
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

GuidedTestEngine& SharedGuidedTestEngine() {
  static GuidedTestEngine engine;
  return engine;
}

}  // namespace

QuickScanOrchestrator::QuickScanOrchestrator()
    : battery_provider_(CreateBatteryProvider()),
      cpu_provider_(CreateCpuProvider()),
      gpu_provider_(CreateGpuProvider()),
      memory_provider_(CreateMemoryProvider()),
      storage_provider_(CreateStorageProvider()),
      thermal_provider_(CreateThermalProvider()),
      network_provider_(CreateNetworkProvider()),
      audio_provider_(CreateAudioProvider()),
      display_provider_(CreateDisplayProvider()),
      camera_provider_(CreateCameraProvider()),
      input_provider_(CreateInputProvider()),
      driver_provider_(CreateDriverProvider()) {}

std::string QuickScanOrchestrator::RunQuickScanJson() const {
  AudioModule audio_module{*audio_provider_};
  BatteryModule battery_module{*battery_provider_};
  CameraModule camera_module{*camera_provider_};
  CpuModule cpu_module{*cpu_provider_};
  DisplayModule display_module{*display_provider_};
  StorageModule storage_module{*storage_provider_};
  GpuModule gpu_module{*gpu_provider_};
  InputModule input_module{*input_provider_};
  MemoryModule memory_module{*memory_provider_};
  NetworkModule network_module{*network_provider_};
  ThermalModule thermal_module{*thermal_provider_};
  DriverModule driver_module{*driver_provider_};

  EventBus bus;
  Scheduler scheduler;
  Logger logger;

  BatteryInfo battery;
  CpuInfo cpu;
  GpuInfo gpu;
  MemoryInfo memory;
  std::vector<StorageDeviceInfo> storage;
  ThermalInfo thermal;
  std::vector<NetworkAdapterInfo> network;
  std::vector<AudioDeviceInfo> audio;
  std::vector<DisplayInfo> displays;
  std::vector<CameraInfo> cameras;
  std::vector<InputDeviceInfo> input;
  DriverScan drivers;

  scheduler.Add({"battery_scan", [&]() {
                   battery = battery_module.Scan();
                   bus.Emit({"battery", "Battery scan completed"});
                   logger.Info("battery", "Battery scan completed", battery.source_path);
                 }});
  scheduler.Add({"cpu_scan", [&]() {
                   cpu = cpu_module.Scan();
                   bus.Emit({"cpu", "CPU scan completed"});
                   logger.Info("cpu", "CPU scan completed", cpu.provider);
                 }});
  scheduler.Add({"gpu_scan", [&]() {
                   gpu = gpu_module.Scan();
                   bus.Emit({"gpu", "GPU scan completed"});
                   logger.Info("gpu", "GPU scan completed", gpu.driver_version);
                 }});
  scheduler.Add({"memory_scan", [&]() {
                   memory = memory_module.Scan();
                   bus.Emit({"memory", "Memory scan completed"});
                   logger.Info("memory", "Memory scan completed", memory.notes);
                 }});
  scheduler.Add({"storage_scan", [&]() {
                   storage = storage_module.Scan();
                   bus.Emit({"storage", "Storage scan completed"});
                   logger.Info("storage", "Storage scan completed", "devices");
                 }});
  scheduler.Add({"thermal_scan", [&]() {
                   thermal = thermal_module.Scan();
                   bus.Emit({"thermal", "Thermal scan completed"});
                   logger.Info("thermal", "Thermal scan completed", thermal.notes);
                 }});
  scheduler.Add({"network_scan", [&]() {
                   network = network_module.Scan();
                   bus.Emit({"network", "Network scan completed"});
                   logger.Info("network", "Network scan completed", "adapters");
                 }});
  scheduler.Add({"audio_scan", [&]() {
                   audio = audio_module.Scan();
                   bus.Emit({"audio", "Audio scan completed"});
                   logger.Info("audio", "Audio scan completed", "devices");
                 }});
  scheduler.Add({"display_scan", [&]() {
                   displays = display_module.Scan();
                   bus.Emit({"display", "Display scan completed"});
                   logger.Info("display", "Display scan completed", "monitors");
                 }});
  scheduler.Add({"camera_scan", [&]() {
                   cameras = camera_module.Scan();
                   bus.Emit({"camera", "Camera scan completed"});
                   logger.Info("camera", "Camera scan completed", "devices");
                 }});
  scheduler.Add({"input_scan", [&]() {
                   input = input_module.Scan();
                   bus.Emit({"input", "Input scan completed"});
                   logger.Info("input", "Input scan completed", "devices");
                 }});
  scheduler.Add({"driver_scan", [&]() {
                   drivers = driver_module.Scan();
                   bus.Emit({"drivers", "Driver scan completed"});
                   logger.Info("drivers", "Driver scan completed", "driver-stack");
                 }});
  scheduler.RunAll();

  auto issues = EvaluateBatteryRules(battery);
  const auto storage_issues = EvaluateStorageRules(storage);
  const auto thermal_issues = EvaluateThermalRules(thermal);
  const auto system_issues =
      EvaluateSystemRules(gpu, memory, network, audio, displays, cameras, input);
  issues.insert(issues.end(), storage_issues.begin(), storage_issues.end());
  issues.insert(issues.end(), thermal_issues.begin(), thermal_issues.end());
  issues.insert(issues.end(), system_issues.begin(), system_issues.end());
  for (const auto& issue : drivers.issues) {
    issues.push_back(issue.device + ": " + issue.message);
  }

  const auto score = ComputeHealthScore(battery, storage, thermal, drivers, issues);

  std::ostringstream json;
  json << "{";
  json << "\"generatedAt\":\"" << TimestampUtc() << "\",";
  json << "\"platform\":\"" << JsonEscape(CurrentPlatformName()) << "\",";
  json << "\"score\":" << score << ",";
  json << "\"battery\":{";
  json << "\"available\":" << JsonBool(battery.available) << ",";
  json << "\"chargePercent\":" << JsonOptionalInt(battery.charge_percent) << ",";
  json << "\"healthPercent\":" << JsonOptionalInt(battery.health_percent) << ",";
  json << "\"charging\":" << JsonBool(battery.charging) << ",";
  json << "\"status\":\"" << JsonEscape(battery.status) << "\",";
  json << "\"sourcePath\":\"" << JsonEscape(battery.source_path) << "\"";
  json << "},";
  json << "\"cpu\":{";
  json << "\"logicalCores\":" << cpu.logical_cores << ",";
  json << "\"architecture\":\"" << JsonEscape(cpu.architecture) << "\",";
  json << "\"provider\":\"" << JsonEscape(cpu.provider) << "\",";
  json << "\"notes\":\"" << JsonEscape(cpu.notes) << "\"";
  json << "},";
  json << "\"gpu\":{";
  json << "\"name\":\"" << JsonEscape(gpu.name) << "\",";
  json << "\"vendor\":\"" << JsonEscape(gpu.vendor) << "\",";
  json << "\"driverVersion\":\"" << JsonEscape(gpu.driver_version) << "\",";
  json << "\"utilizationPercent\":" << JsonOptionalInt(gpu.utilization_percent) << ",";
  json << "\"temperatureCelsius\":" << JsonOptionalInt(gpu.temperature_celsius) << ",";
  json << "\"vramMb\":" << JsonOptionalInt(gpu.vram_mb) << ",";
  json << "\"available\":" << JsonBool(gpu.available);
  json << "},";
  json << "\"memory\":{";
  json << "\"totalMb\":" << memory.total_mb << ",";
  json << "\"availableMb\":" << memory.available_mb << ",";
  json << "\"slotsUsed\":" << JsonOptionalInt(memory.slots_used) << ",";
  json << "\"speedMhz\":" << JsonOptionalInt(memory.speed_mhz) << ",";
  json << "\"notes\":\"" << JsonEscape(memory.notes) << "\"";
  json << "},";
  json << "\"storage\":[";
  for (std::size_t index = 0; index < storage.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"id\":\"" << JsonEscape(storage[index].id) << "\",";
    json << "\"name\":\"" << JsonEscape(storage[index].name) << "\",";
    json << "\"type\":\"" << JsonEscape(storage[index].type) << "\",";
    json << "\"healthPercent\":" << JsonOptionalInt(storage[index].health_percent) << ",";
    json << "\"temperatureCelsius\":" << JsonOptionalInt(storage[index].temperature_celsius) << ",";
    json << "\"freeSpaceGb\":" << JsonOptionalInt(storage[index].free_space_gb) << ",";
    json << "\"totalSpaceGb\":" << JsonOptionalInt(storage[index].total_space_gb);
    json << "}";
  }
  json << "],";
  json << "\"thermal\":{";
  json << "\"cpuTempCelsius\":" << JsonOptionalInt(thermal.cpu_temp_celsius) << ",";
  json << "\"gpuTempCelsius\":" << JsonOptionalInt(thermal.gpu_temp_celsius) << ",";
  json << "\"fanRpm\":" << JsonOptionalInt(thermal.fan_rpm) << ",";
  json << "\"notes\":\"" << JsonEscape(thermal.notes) << "\"";
  json << "},";
  json << "\"network\":[";
  for (std::size_t index = 0; index < network.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"name\":\"" << JsonEscape(network[index].name) << "\",";
    json << "\"type\":\"" << JsonEscape(network[index].type) << "\",";
    json << "\"connected\":" << JsonBool(network[index].connected) << ",";
    json << "\"notes\":\"" << JsonEscape(network[index].notes) << "\"";
    json << "}";
  }
  json << "],";
  json << "\"audio\":[";
  for (std::size_t index = 0; index < audio.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"name\":\"" << JsonEscape(audio[index].name) << "\",";
    json << "\"direction\":\"" << JsonEscape(audio[index].direction) << "\",";
    json << "\"defaultDevice\":" << JsonBool(audio[index].default_device) << ",";
    json << "\"notes\":\"" << JsonEscape(audio[index].notes) << "\"";
    json << "}";
  }
  json << "],";
  json << "\"displays\":[";
  for (std::size_t index = 0; index < displays.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"name\":\"" << JsonEscape(displays[index].name) << "\",";
    json << "\"resolution\":\"" << JsonEscape(displays[index].resolution) << "\",";
    json << "\"refreshHz\":" << JsonOptionalInt(displays[index].refresh_hz) << ",";
    json << "\"primary\":" << JsonBool(displays[index].primary);
    json << "}";
  }
  json << "],";
  json << "\"cameras\":[";
  for (std::size_t index = 0; index < cameras.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"name\":\"" << JsonEscape(cameras[index].name) << "\",";
    json << "\"accessible\":" << JsonBool(cameras[index].accessible) << ",";
    json << "\"notes\":\"" << JsonEscape(cameras[index].notes) << "\"";
    json << "}";
  }
  json << "],";
  json << "\"input\":[";
  for (std::size_t index = 0; index < input.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"name\":\"" << JsonEscape(input[index].name) << "\",";
    json << "\"type\":\"" << JsonEscape(input[index].type) << "\",";
    json << "\"available\":" << JsonBool(input[index].available);
    json << "}";
  }
  json << "],";
  json << "\"monitoring\":{";
  json << "\"intervalSeconds\":5,";
  json << "\"throttleOnBatterySaver\":true,";
  json << "\"watch\":[\"battery\",\"temps\",\"adapter\"],";
  json << "\"maxSamples\":24";
  json << "},";
  json << "\"drivers\":{";
  json << "\"healthy\":" << JsonBool(drivers.healthy) << ",";
  json << "\"issues\":[";
  for (std::size_t index = 0; index < drivers.issues.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"device\":\"" << JsonEscape(drivers.issues[index].device) << "\",";
    json << "\"severity\":\"" << JsonEscape(drivers.issues[index].severity) << "\",";
    json << "\"message\":\"" << JsonEscape(drivers.issues[index].message) << "\"";
    json << "}";
  }
  json << "]";
  json << "},";
  json << "\"issues\":[";
  for (std::size_t index = 0; index < issues.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "\"" << JsonEscape(issues[index]) << "\"";
  }
  json << "],";
  json << "\"summary\":\""
       << JsonEscape(issues.empty() ? "Quick scan completed without critical issues."
                                    : issues.front())
       << "\",";
  json << "\"events\":[";
  const auto& events = bus.Snapshot();
  for (std::size_t index = 0; index < events.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"category\":\"" << JsonEscape(events[index].category) << "\",";
    json << "\"message\":\"" << JsonEscape(events[index].message) << "\"";
    json << "}";
  }
  json << "],";
  json << "\"logs\":[";
  const auto& logs = logger.Entries();
  for (std::size_t index = 0; index < logs.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"timestamp\":\"" << JsonEscape(logs[index].timestamp) << "\",";
    json << "\"module\":\"" << JsonEscape(logs[index].module) << "\",";
    json << "\"severity\":\"" << JsonEscape(logs[index].severity) << "\",";
    json << "\"message\":\"" << JsonEscape(logs[index].message) << "\",";
    json << "\"rawSource\":\"" << JsonEscape(logs[index].raw_source) << "\"";
    json << "}";
  }
  json << "],";
  json << "\"source\":\"native-ffi\"";
  json << "}";
  return json.str();
}

std::string QuickScanOrchestrator::RunFullScanJson() const {
  std::ostringstream json;
  json << "{";
  json << "\"quickScan\":" << RunQuickScanJson() << ",";
  json << "\"guidedTests\":" << GuidedTestCatalogJson() << ",";
  json << "\"reports\":{";
  json << "\"formats\":[\"json\",\"txt\",\"html\"],";
  json << "\"retention\":\"session-only\",";
  json << "\"security\":{";
  json << "\"telemetryDefault\":false,";
  json << "\"basicScansRequireAdmin\":false,";
  json << "\"advancedTestsRequireElevation\":true";
  json << "}";
  json << "}";
  json << "}";
  return json.str();
}

std::string QuickScanOrchestrator::GuidedTestCatalogJson() const {
  const auto tests = SharedGuidedTestEngine().Catalog();
  std::ostringstream json;
  json << "[";
  for (std::size_t index = 0; index < tests.size(); ++index) {
    if (index > 0) {
      json << ",";
    }
    json << "{";
    json << "\"id\":\"" << JsonEscape(tests[index].id) << "\",";
    json << "\"title\":\"" << JsonEscape(tests[index].title) << "\",";
    json << "\"category\":\"" << JsonEscape(tests[index].category) << "\",";
    json << "\"steps\":[";
    for (std::size_t step_index = 0; step_index < tests[index].steps.size(); ++step_index) {
      if (step_index > 0) {
        json << ",";
      }
      json << "{";
      json << "\"id\":\"" << JsonEscape(tests[index].steps[step_index].id) << "\",";
      json << "\"title\":\"" << JsonEscape(tests[index].steps[step_index].title) << "\",";
      json << "\"instruction\":\"" << JsonEscape(tests[index].steps[step_index].instruction)
           << "\"";
      json << "}";
    }
    json << "]";
    json << "}";
  }
  json << "]";
  return json.str();
}

std::string QuickScanOrchestrator::StartGuidedTest(const std::string& test_id) const {
  return GuidedTestSessionToJson(SharedGuidedTestEngine().Start(test_id));
}

std::string QuickScanOrchestrator::PollGuidedTest(const std::string& test_id) const {
  return GuidedTestSessionToJson(SharedGuidedTestEngine().Poll(test_id));
}

std::string QuickScanOrchestrator::RestoreGuidedTest(const std::string& test_id) const {
  return GuidedTestSessionToJson(SharedGuidedTestEngine().RestoreSession(test_id));
}

std::string QuickScanOrchestrator::SubmitGuidedTestEvent(
    const std::string& test_id,
    const std::string& event_name) const {
  return GuidedTestSessionToJson(SharedGuidedTestEngine().SubmitEvent(test_id, event_name));
}

}  // namespace phd
