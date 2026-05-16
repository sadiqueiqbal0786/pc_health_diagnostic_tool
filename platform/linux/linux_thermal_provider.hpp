#pragma once

#include "core/contracts/thermal.hpp"

namespace phd {

class LinuxThermalProvider : public IThermalProvider {
 public:
  ThermalInfo Read() override;
};

}  // namespace phd
