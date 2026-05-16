#pragma once

#include "core/contracts/thermal.hpp"

namespace phd {

class ThermalModule {
 public:
  explicit ThermalModule(IThermalProvider& provider) : provider_(provider) {}

  ThermalInfo Scan() { return provider_.Read(); }

 private:
  IThermalProvider& provider_;
};

}  // namespace phd
