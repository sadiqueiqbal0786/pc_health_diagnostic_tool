#pragma once

#include "core/contracts/storage.hpp"

namespace phd {

class WindowsStorageProvider : public IStorageProvider {
 public:
  std::vector<StorageDeviceInfo> ReadAll() override;
};

}  // namespace phd
