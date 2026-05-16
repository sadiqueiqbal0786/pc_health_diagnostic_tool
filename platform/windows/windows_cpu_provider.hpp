#pragma once

#include "core/contracts/cpu.hpp"

namespace phd {

class WindowsCpuProvider : public ICPUProvider {
 public:
  CpuInfo Read() override;
};

}  // namespace phd
