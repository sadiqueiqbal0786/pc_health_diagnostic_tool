#pragma once

#include "core/contracts/network.hpp"

namespace phd {

class LinuxNetworkProvider : public INetworkProvider {
 public:
  std::vector<NetworkAdapterInfo> ReadAll() override;
};

}  // namespace phd
