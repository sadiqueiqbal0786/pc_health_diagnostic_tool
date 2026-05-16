#pragma once

#include "core/contracts/storage.hpp"

namespace phd {

class LinuxStorageProvider : public IStorageProvider {
 public:
  std::vector<StorageDeviceInfo> ReadAll() override;
};

}  // namespace phd
