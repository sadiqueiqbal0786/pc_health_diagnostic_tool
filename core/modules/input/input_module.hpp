#pragma once

#include <vector>

#include "core/contracts/input.hpp"

namespace phd {

class InputModule {
 public:
  explicit InputModule(IInputProvider& provider) : provider_(provider) {}

  std::vector<InputDeviceInfo> Scan() { return provider_.ReadAll(); }

 private:
  IInputProvider& provider_;
};

}  // namespace phd
