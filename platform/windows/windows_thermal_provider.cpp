#include "platform/windows/windows_thermal_provider.hpp"

#include <limits>
#include <string>

#include "platform/windows/wmi_utils.hpp"

namespace phd {

ThermalInfo WindowsThermalProvider::Read() {
  ThermalInfo info;

  const auto cpu_rows = ExecuteWmiQuery(
      L"SELECT CurrentTemperature FROM MSAcpi_ThermalZoneTemperature",
      L"ROOT\\WMI");
  if (!cpu_rows.empty()) {
    auto value_it = cpu_rows.front().find("CurrentTemperature");
    if (value_it != cpu_rows.front().end() && !value_it->second.empty()) {
      try {
        const auto kelvin_tenths = std::stoll(value_it->second);
        info.cpu_temp_celsius = static_cast<int>((kelvin_tenths / 10) - 273);
      } catch (...) {
      }
    }
  }

  const auto fan_rows = ExecuteWmiQuery(L"SELECT DesiredSpeed FROM Win32_Fan");
  if (!fan_rows.empty()) {
    auto speed_it = fan_rows.front().find("DesiredSpeed");
    if (speed_it != fan_rows.front().end() && !speed_it->second.empty()) {
      try {
        info.fan_rpm = std::stoi(speed_it->second);
      } catch (...) {
      }
    }
  }

  info.notes =
      info.cpu_temp_celsius.has_value()
          ? "Thermal telemetry via WMI (ACPI thermal zone / Win32_Fan where exposed)."
          : "Thermal telemetry unavailable from WMI on this system.";
  return info;
}

}  // namespace phd
