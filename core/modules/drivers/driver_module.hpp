#pragma once

#include "core/contracts/driver.hpp"

namespace phd {

class DriverModule {
 public:
  explicit DriverModule(IDriverProvider& provider) : provider_(provider) {}

  DriverScan Scan() { return provider_.Read(); }

 private:
  IDriverProvider& provider_;
};

}  // namespace phd
