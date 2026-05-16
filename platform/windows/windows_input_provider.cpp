#include "platform/windows/windows_input_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace phd {

std::vector<InputDeviceInfo> WindowsInputProvider::ReadAll() {
  UINT device_count = 0;
  if (GetRawInputDeviceList(nullptr, &device_count, sizeof(RAWINPUTDEVICELIST)) != 0 ||
      device_count == 0) {
    return {{"Keyboard", "keyboard", true}, {"Pointer", "pointer", true}};
  }

  std::vector<RAWINPUTDEVICELIST> raw_devices(device_count);
  if (GetRawInputDeviceList(
          raw_devices.data(), &device_count, sizeof(RAWINPUTDEVICELIST)) == static_cast<UINT>(-1)) {
    return {{"Keyboard", "keyboard", true}, {"Pointer", "pointer", true}};
  }

  std::unordered_map<std::string, bool> seen;
  std::vector<InputDeviceInfo> devices;
  for (const auto& raw_device : raw_devices) {
    InputDeviceInfo info;
    switch (raw_device.dwType) {
      case RIM_TYPEKEYBOARD:
        info.name = "Keyboard";
        info.type = "keyboard";
        break;
      case RIM_TYPEMOUSE:
        info.name = "Pointer Device";
        info.type = "pointer";
        break;
      case RIM_TYPEHID:
        info.name = "HID Device";
        info.type = "hid";
        break;
      default:
        continue;
    }

    info.available = true;
    const std::string key = info.name + ":" + info.type;
    if (!seen.contains(key)) {
      seen[key] = true;
      devices.push_back(std::move(info));
    }
  }

  return devices;
}

}  // namespace phd
