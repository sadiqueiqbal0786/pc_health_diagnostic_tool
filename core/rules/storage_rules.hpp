#pragma once

#include <vector>

#include "core/contracts/storage.hpp"

namespace phd {

std::vector<std::string> EvaluateStorageRules(const std::vector<StorageDeviceInfo>& devices);

}  // namespace phd
