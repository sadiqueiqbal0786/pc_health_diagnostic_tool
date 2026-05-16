#pragma once

#include <optional>
#include <string>

namespace phd {

struct GpuInfo {
  std::string name = "Unknown GPU";
  std::string vendor = "unknown";
  std::string driver_version = "unknown";
  std::optional<int> utilization_percent;
  std::optional<int> temperature_celsius;
  std::optional<int> vram_mb;
  bool available = false;
};

class IGpuProvider {
 public:
  virtual ~IGpuProvider() = default;
  virtual GpuInfo Read() = 0;
};

}  // namespace phd
