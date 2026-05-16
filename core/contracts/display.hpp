#pragma once

#include <optional>
#include <string>
#include <vector>

namespace phd {

struct DisplayInfo {
  std::string name;
  std::string resolution;
  std::optional<int> refresh_hz;
  bool primary = false;
};

class IDisplayProvider {
 public:
  virtual ~IDisplayProvider() = default;
  virtual std::vector<DisplayInfo> ReadAll() = 0;
};

}  // namespace phd
