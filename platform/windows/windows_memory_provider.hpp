#pragma once

#include "core/contracts/memory.hpp"

namespace phd {

class WindowsMemoryProvider : public IMemoryProvider {
 public:
  MemoryInfo Read() override;
};

}  // namespace phd
