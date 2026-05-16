#include "platform/linux/linux_network_provider.hpp"

namespace phd {

std::vector<NetworkAdapterInfo> LinuxNetworkProvider::ReadAll() {
  return {{"eth0", "ethernet", true, "Placeholder adapter"}};
}

}  // namespace phd
