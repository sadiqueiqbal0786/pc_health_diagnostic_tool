#pragma once

#include "core/contracts/driver.hpp"

namespace phd {

class WindowsDriverProvider : public IDriverProvider {
 public:
  DriverScan Read() override;
};

}  // namespace phd
