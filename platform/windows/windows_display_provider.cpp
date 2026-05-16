#include "platform/windows/windows_display_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <string>
#include <utility>

#include "platform/windows/windows_utils.hpp"

namespace phd {

std::vector<DisplayInfo> WindowsDisplayProvider::ReadAll() {
  std::vector<DisplayInfo> displays;
  for (DWORD index = 0;; ++index) {
    DISPLAY_DEVICEW adapter{};
    adapter.cb = sizeof(adapter);
    if (!EnumDisplayDevicesW(nullptr, index, &adapter, 0)) {
      break;
    }

    if ((adapter.StateFlags & DISPLAY_DEVICE_ACTIVE) == 0) {
      continue;
    }

    DEVMODEW mode{};
    mode.dmSize = sizeof(mode);
    if (!EnumDisplaySettingsW(adapter.DeviceName, ENUM_CURRENT_SETTINGS, &mode)) {
      continue;
    }

    DisplayInfo info;
    info.name = Narrow(adapter.DeviceString);
    info.resolution =
        std::to_string(mode.dmPelsWidth) + "x" + std::to_string(mode.dmPelsHeight);
    info.refresh_hz = static_cast<int>(mode.dmDisplayFrequency);
    info.primary = (adapter.StateFlags & DISPLAY_DEVICE_PRIMARY_DEVICE) != 0;
    displays.push_back(std::move(info));
  }
  return displays;
}

}  // namespace phd
