#include "platform/windows/windows_battery_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace phd {

BatteryInfo WindowsBatteryProvider::Read() {
  SYSTEM_POWER_STATUS status{};
  if (!GetSystemPowerStatus(&status)) {
    return {};
  }

  BatteryInfo battery;
  battery.available = status.BatteryFlag != 128;
  battery.charge_percent =
      status.BatteryLifePercent == 255 ? std::optional<int>{} : std::optional<int>{status.BatteryLifePercent};
  battery.charging = status.ACLineStatus == 1;
  battery.status = battery.charging ? "Charging" : "Discharging";
  battery.source_path = "GetSystemPowerStatus";

  if (!battery.available) {
    battery.status = "Battery unavailable";
    return battery;
  }

  return battery;
}

}  // namespace phd
