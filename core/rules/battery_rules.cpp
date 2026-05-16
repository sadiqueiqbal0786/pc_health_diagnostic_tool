#include "core/rules/battery_rules.hpp"

namespace phd {

std::vector<std::string> EvaluateBatteryRules(const BatteryInfo& battery) {
  std::vector<std::string> issues;

  if (!battery.available) {
    issues.emplace_back("No battery detected. This is expected for desktops.");
    return issues;
  }

  if (battery.health_percent.has_value() && *battery.health_percent < 75) {
    issues.emplace_back("Battery degradation detected.");
  }

  if (battery.charging && battery.charge_percent.has_value() && *battery.charge_percent >= 98) {
    issues.emplace_back("Battery is near full charge; verify that charge state can still change.");
  }

  if (!battery.charging && battery.charge_percent.has_value() && *battery.charge_percent <= 15) {
    issues.emplace_back("Battery is critically low.");
  }

  return issues;
}

}  // namespace phd
