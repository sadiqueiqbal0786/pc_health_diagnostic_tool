#pragma once

#include <optional>
#include <string>
#include <vector>

namespace phd {

struct StorageDeviceInfo {
  std::string id;
  std::string name;
  std::string type;
  std::optional<int> health_percent;
  std::optional<int> temperature_celsius;
  std::optional<int> free_space_gb;
  std::optional<int> total_space_gb;
  std::vector<std::string> issues;
};

class IStorageProvider {
 public:
  virtual ~IStorageProvider() = default;
  virtual std::vector<StorageDeviceInfo> ReadAll() = 0;
};

}  // namespace phd
