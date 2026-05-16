#pragma once

#include "core/contracts/memory.hpp"

namespace phd {

class LinuxMemoryProvider : public IMemoryProvider {
 public:
  MemoryInfo Read() override;
};

}  // namespace phd
