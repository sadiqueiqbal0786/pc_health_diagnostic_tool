#pragma once

#include <vector>

#include "core/contracts/battery.hpp"

namespace phd {

std::vector<std::string> EvaluateBatteryRules(const BatteryInfo& battery);

}  // namespace phd
