#pragma once

#include <optional>
#include <string>

namespace phd {

struct BatteryInfo {
  bool available = false;
  std::optional<int> charge_percent;
  std::optional<int> health_percent;
  bool charging = false;
  std::string status = "Battery unavailable";
  std::string source_path;
};

class IBatteryProvider {
 public:
  virtual ~IBatteryProvider() = default;
  virtual BatteryInfo Read() = 0;
};

}  // namespace phd
