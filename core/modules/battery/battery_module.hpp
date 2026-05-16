#pragma once

#include "core/contracts/battery.hpp"

namespace phd {

class BatteryModule {
 public:
  explicit BatteryModule(IBatteryProvider& provider) : provider_(provider) {}

  BatteryInfo Scan() { return provider_.Read(); }

 private:
  IBatteryProvider& provider_;
};

}  // namespace phd
