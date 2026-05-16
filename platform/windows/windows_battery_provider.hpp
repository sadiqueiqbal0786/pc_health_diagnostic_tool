#pragma once

#include "core/contracts/battery.hpp"

namespace phd {

class WindowsBatteryProvider : public IBatteryProvider {
 public:
  BatteryInfo Read() override;
};

}  // namespace phd
