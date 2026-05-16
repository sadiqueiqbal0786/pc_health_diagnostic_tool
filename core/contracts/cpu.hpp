#pragma once

#include <string>

namespace phd {

struct CpuInfo {
  int logical_cores = 0;
  std::string architecture = "unknown";
  std::string provider = "native";
  std::string notes;
};

class ICPUProvider {
 public:
  virtual ~ICPUProvider() = default;
  virtual CpuInfo Read() = 0;
};

}  // namespace phd
