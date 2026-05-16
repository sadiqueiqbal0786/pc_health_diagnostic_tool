#include "platform/linux/linux_memory_provider.hpp"

namespace phd {

MemoryInfo LinuxMemoryProvider::Read() {
  return {16384, 8192, {}, {}, "Memory placeholder until /proc/meminfo parser is added."};
}

}  // namespace phd
