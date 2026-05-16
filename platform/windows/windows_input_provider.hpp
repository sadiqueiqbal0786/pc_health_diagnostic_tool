#pragma once

#include "core/contracts/input.hpp"

namespace phd {

class WindowsInputProvider : public IInputProvider {
 public:
  std::vector<InputDeviceInfo> ReadAll() override;
};

}  // namespace phd
