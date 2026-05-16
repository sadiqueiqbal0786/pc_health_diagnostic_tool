#include "platform/linux/linux_camera_provider.hpp"

namespace phd {

std::vector<CameraInfo> LinuxCameraProvider::ReadAll() {
  return {{"Integrated Camera", false, "Placeholder until V4L2 enumeration is added."}};
}

}  // namespace phd
