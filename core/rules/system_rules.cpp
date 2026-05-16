#include "core/rules/system_rules.hpp"

namespace phd {

std::vector<std::string> EvaluateSystemRules(
    const GpuInfo& gpu,
    const MemoryInfo& memory,
    const std::vector<NetworkAdapterInfo>& network,
    const std::vector<AudioDeviceInfo>& audio,
    const std::vector<DisplayInfo>& displays,
    const std::vector<CameraInfo>& cameras,
    const std::vector<InputDeviceInfo>& input) {
  std::vector<std::string> issues;

  if (!gpu.available) {
    issues.emplace_back("No GPU telemetry is currently available.");
  }
  if (memory.total_mb > 0 && memory.available_mb < memory.total_mb / 10) {
    issues.emplace_back("Available memory is below 10% of total capacity.");
  }
  if (!network.empty()) {
    bool any_connected = false;
    for (const auto& adapter : network) {
      any_connected = any_connected || adapter.connected;
    }
    if (!any_connected) {
      issues.emplace_back("No active network adapter is connected.");
    }
  }
  if (audio.empty()) {
    issues.emplace_back("No audio devices were enumerated.");
  }
  if (displays.empty()) {
    issues.emplace_back("No displays were detected.");
  }
  for (const auto& camera : cameras) {
    if (!camera.accessible) {
      issues.push_back(camera.name + " could not be opened.");
    }
  }
  if (input.empty()) {
    issues.emplace_back("No input devices were reported.");
  }

  return issues;
}

}  // namespace phd
