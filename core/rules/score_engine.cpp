#include "core/rules/score_engine.hpp"

#include <algorithm>

namespace phd {

int ComputeHealthScore(
    const BatteryInfo& battery,
    const std::vector<StorageDeviceInfo>& storage,
    const ThermalInfo& thermal,
    const DriverScan& driver_scan,
    const std::vector<std::string>& issues) {
  int score = 94;

  if (!battery.available) {
    score = 85;
  }

  if (battery.health_percent.has_value()) {
    score = std::min(score, std::max(35, *battery.health_percent));
  }

  for (const auto& device : storage) {
    if (device.health_percent.has_value()) {
      score = std::min(score, std::max(40, *device.health_percent));
    }
  }

  if (thermal.cpu_temp_celsius.has_value() && *thermal.cpu_temp_celsius >= 90) {
    score -= 12;
  }

  if (!driver_scan.healthy) {
    score -= static_cast<int>(driver_scan.issues.size()) * 7;
  }

  score -= static_cast<int>(issues.size()) * 5;
  return std::clamp(score, 0, 100);
}

}  // namespace phd
