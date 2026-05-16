#pragma once

#include "core/contracts/network.hpp"

namespace phd {

class WindowsNetworkProvider : public INetworkProvider {
 public:
  std::vector<NetworkAdapterInfo> ReadAll() override;
};

}  // namespace phd
