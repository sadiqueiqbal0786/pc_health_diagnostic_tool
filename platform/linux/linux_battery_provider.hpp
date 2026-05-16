#pragma once

#include "core/contracts/battery.hpp"

namespace phd {

class LinuxBatteryProvider : public IBatteryProvider {
 public:
  BatteryInfo Read() override;
};

}  // namespace phd
