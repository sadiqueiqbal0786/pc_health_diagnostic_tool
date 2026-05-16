#pragma once

#include <string>
#include <vector>

namespace phd {

struct InputDeviceInfo {
  std::string name;
  std::string type;
  bool available = false;
};

class IInputProvider {
 public:
  virtual ~IInputProvider() = default;
  virtual std::vector<InputDeviceInfo> ReadAll() = 0;
};

}  // namespace phd
