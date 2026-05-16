#include "platform/linux/linux_cpu_provider.hpp"

#include <thread>

namespace phd {

CpuInfo LinuxCpuProvider::Read() {
  CpuInfo info;
  info.logical_cores = static_cast<int>(std::thread::hardware_concurrency());
  info.architecture = "x86_64";
  info.provider = "linux-sysfs";
  info.notes = "Initial topology probe only.";
  return info;
}

}  // namespace phd
