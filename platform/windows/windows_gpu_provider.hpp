#pragma once

#include "core/contracts/gpu.hpp"

namespace phd {

class WindowsGpuProvider : public IGpuProvider {
 public:
  GpuInfo Read() override;
};

}  // namespace phd
