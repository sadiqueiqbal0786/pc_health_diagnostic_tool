#pragma once

#include "core/contracts/cpu.hpp"

namespace phd {

class CpuModule {
 public:
  explicit CpuModule(ICPUProvider& provider) : provider_(provider) {}

  CpuInfo Scan() { return provider_.Read(); }

 private:
  ICPUProvider& provider_;
};

}  // namespace phd
