#include "platform/linux/linux_storage_provider.hpp"

namespace phd {

std::vector<StorageDeviceInfo> LinuxStorageProvider::ReadAll() {
  return {
      {"rootfs", "Root Filesystem", "ssd", 92, 38, 128, 512, {}},
  };
}

}  // namespace phd
