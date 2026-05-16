#pragma once

#include "core/contracts/gpu.hpp"

namespace phd {

class GpuModule {
 public:
  explicit GpuModule(IGpuProvider& provider) : provider_(provider) {}

  GpuInfo Scan() { return provider_.Read(); }

 private:
  IGpuProvider& provider_;
};

}  // namespace phd
