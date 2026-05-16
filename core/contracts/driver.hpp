#pragma once

#include <string>
#include <vector>

namespace phd {

struct DriverIssue {
  std::string device;
  std::string severity;
  std::string message;
};

struct DriverScan {
  bool healthy = true;
  std::vector<DriverIssue> issues;
};

class IDriverProvider {
 public:
  virtual ~IDriverProvider() = default;
  virtual DriverScan Read() = 0;
};

}  // namespace phd
