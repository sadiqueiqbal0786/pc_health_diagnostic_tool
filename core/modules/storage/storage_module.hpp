#pragma once

#include <vector>

#include "core/contracts/storage.hpp"

namespace phd {

class StorageModule {
 public:
  explicit StorageModule(IStorageProvider& provider) : provider_(provider) {}

  std::vector<StorageDeviceInfo> Scan() { return provider_.ReadAll(); }

 private:
  IStorageProvider& provider_;
};

}  // namespace phd
