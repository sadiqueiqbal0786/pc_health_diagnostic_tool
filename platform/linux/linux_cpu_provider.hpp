#pragma once

#include "core/contracts/cpu.hpp"

namespace phd {

class LinuxCpuProvider : public ICPUProvider {
 public:
  CpuInfo Read() override;
};

}  // namespace phd
