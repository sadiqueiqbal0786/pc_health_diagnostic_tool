#pragma once

#include "core/contracts/thermal.hpp"

namespace phd {

class WindowsThermalProvider : public IThermalProvider {
 public:
  ThermalInfo Read() override;
};

}  // namespace phd
