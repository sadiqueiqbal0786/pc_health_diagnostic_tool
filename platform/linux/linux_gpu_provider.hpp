#pragma once

#include "core/contracts/gpu.hpp"

namespace phd {

class LinuxGpuProvider : public IGpuProvider {
 public:
  GpuInfo Read() override;
};

}  // namespace phd
