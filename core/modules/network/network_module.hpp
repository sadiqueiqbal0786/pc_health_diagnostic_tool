#pragma once

#include <vector>

#include "core/contracts/network.hpp"

namespace phd {

class NetworkModule {
 public:
  explicit NetworkModule(INetworkProvider& provider) : provider_(provider) {}

  std::vector<NetworkAdapterInfo> Scan() { return provider_.ReadAll(); }

 private:
  INetworkProvider& provider_;
};

}  // namespace phd
