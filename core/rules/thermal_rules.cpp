#include "core/rules/thermal_rules.hpp"

namespace phd {

std::vector<std::string> EvaluateThermalRules(const ThermalInfo& thermal) {
  std::vector<std::string> issues;

  if (thermal.cpu_temp_celsius.has_value() && *thermal.cpu_temp_celsius >= 90) {
    issues.emplace_back("CPU temperature is in a throttling range.");
  }
  if (thermal.gpu_temp_celsius.has_value() && *thermal.gpu_temp_celsius >= 88) {
    issues.emplace_back("GPU temperature is unusually high.");
  }
  if (thermal.fan_rpm.has_value() && *thermal.fan_rpm == 0 &&
      thermal.cpu_temp_celsius.has_value() && *thermal.cpu_temp_celsius >= 75) {
    issues.emplace_back("Fan reports zero RPM while temperatures are elevated.");
  }

  return issues;
}

}  // namespace phd
