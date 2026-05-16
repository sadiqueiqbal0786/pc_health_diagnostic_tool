#pragma once

#include "core/contracts/driver.hpp"

namespace phd {

class LinuxDriverProvider : public IDriverProvider {
 public:
  DriverScan Read() override;
};

}  // namespace phd
