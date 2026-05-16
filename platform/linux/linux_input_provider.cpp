#include "platform/linux/linux_input_provider.hpp"

namespace phd {

std::vector<InputDeviceInfo> LinuxInputProvider::ReadAll() {
  return {{"AT Keyboard", "keyboard", true}, {"Touchpad", "touchpad", true}};
}

}  // namespace phd
