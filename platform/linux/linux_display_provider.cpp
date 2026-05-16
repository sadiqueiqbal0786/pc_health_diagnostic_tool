#include "platform/linux/linux_display_provider.hpp"

namespace phd {

std::vector<DisplayInfo> LinuxDisplayProvider::ReadAll() {
  return {{"Built-in Display", "1920x1080", 60, true}};
}

}  // namespace phd
