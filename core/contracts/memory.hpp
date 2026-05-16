#pragma once

#include <optional>
#include <string>

namespace phd {

struct MemoryInfo {
  int total_mb = 0;
  int available_mb = 0;
  std::optional<int> slots_used;
  std::optional<int> speed_mhz;
  std::string notes;
};

class IMemoryProvider {
 public:
  virtual ~IMemoryProvider() = default;
  virtual MemoryInfo Read() = 0;
};

}  // namespace phd
