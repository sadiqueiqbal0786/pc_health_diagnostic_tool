#pragma once

#include <string>
#include <vector>

namespace phd {

struct NetworkAdapterInfo {
  std::string name;
  std::string type;
  bool connected = false;
  std::string notes;
};

class INetworkProvider {
 public:
  virtual ~INetworkProvider() = default;
  virtual std::vector<NetworkAdapterInfo> ReadAll() = 0;
};

}  // namespace phd
