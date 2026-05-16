#pragma once

#include "core/contracts/memory.hpp"

namespace phd {

class MemoryModule {
 public:
  explicit MemoryModule(IMemoryProvider& provider) : provider_(provider) {}

  MemoryInfo Scan() { return provider_.Read(); }

 private:
  IMemoryProvider& provider_;
};

}  // namespace phd
