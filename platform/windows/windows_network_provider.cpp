#include "platform/windows/windows_network_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "platform/windows/windows_utils.hpp"

#pragma comment(lib, "iphlpapi.lib")

namespace {

std::string InterfaceTypeLabel(ULONG type) {
  switch (type) {
    case IF_TYPE_ETHERNET_CSMACD:
      return "ethernet";
    case IF_TYPE_IEEE80211:
      return "wireless";
    case IF_TYPE_SOFTWARE_LOOPBACK:
      return "loopback";
    default:
      return "network";
  }
}

}  // namespace

namespace phd {

std::vector<NetworkAdapterInfo> WindowsNetworkProvider::ReadAll() {
  std::vector<NetworkAdapterInfo> adapters;

  ULONG buffer_size = 16 * 1024;
  std::vector<std::byte> buffer(buffer_size);
  IP_ADAPTER_ADDRESSES* addresses =
      reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());

  DWORD result = GetAdaptersAddresses(
      AF_UNSPEC,
      GAA_FLAG_INCLUDE_PREFIX | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST,
      nullptr,
      addresses,
      &buffer_size);

  if (result == ERROR_BUFFER_OVERFLOW) {
    buffer.resize(buffer_size);
    addresses = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());
    result = GetAdaptersAddresses(
        AF_UNSPEC,
        GAA_FLAG_INCLUDE_PREFIX | GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST,
        nullptr,
        addresses,
        &buffer_size);
  }

  if (result != NO_ERROR) {
    return adapters;
  }

  for (auto* adapter = addresses; adapter != nullptr; adapter = adapter->Next) {
    if (adapter->OperStatus == IfOperStatusNotPresent) {
      continue;
    }

    NetworkAdapterInfo info;
    info.name = Narrow(adapter->FriendlyName != nullptr ? adapter->FriendlyName : L"Adapter");
    info.type = InterfaceTypeLabel(adapter->IfType);
    info.connected = adapter->OperStatus == IfOperStatusUp;
    info.notes = adapter->Dhcpv4Enabled ? "DHCP enabled" : "Static or unavailable DHCP";
    adapters.push_back(std::move(info));
  }

  return adapters;
}

}  // namespace phd
