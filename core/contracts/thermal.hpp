#pragma once

#include <optional>
#include <string>

namespace phd {

struct ThermalInfo {
  std::optional<int> cpu_temp_celsius;
  std::optional<int> gpu_temp_celsius;
  std::optional<int> fan_rpm;
  std::string notes;
};

class IThermalProvider {
 public:
  virtual ~IThermalProvider() = default;
  virtual ThermalInfo Read() = 0;
};

}  // namespace phd
