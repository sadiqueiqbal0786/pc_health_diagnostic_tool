#pragma once

#include <vector>

#include "core/contracts/thermal.hpp"

namespace phd {

std::vector<std::string> EvaluateThermalRules(const ThermalInfo& thermal);

}  // namespace phd
