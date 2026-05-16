#include "platform/linux/linux_gpu_provider.hpp"

namespace phd {

GpuInfo LinuxGpuProvider::Read() {
  return {"Generic Linux GPU", "unknown", "kernel", {}, {}, {}, false};
}

}  // namespace phd
