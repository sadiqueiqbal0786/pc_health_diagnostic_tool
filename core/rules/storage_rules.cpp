#include "core/rules/storage_rules.hpp"

namespace phd {

std::vector<std::string> EvaluateStorageRules(const std::vector<StorageDeviceInfo>& devices) {
  std::vector<std::string> issues;

  for (const auto& device : devices) {
    if (device.health_percent.has_value() && *device.health_percent < 70) {
      issues.push_back(device.name + " shows storage wear.");
    }
    if (device.free_space_gb.has_value() && *device.free_space_gb < 20) {
      issues.push_back(device.name + " is low on free space.");
    }
    if (device.temperature_celsius.has_value() && *device.temperature_celsius > 65) {
      issues.push_back(device.name + " reports elevated drive temperature.");
    }
    for (const auto& issue : device.issues) {
      issues.push_back(device.name + ": " + issue);
    }
  }

  return issues;
}

}  // namespace phd
