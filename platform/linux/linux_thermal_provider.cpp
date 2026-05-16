#include "platform/linux/linux_thermal_provider.hpp"

namespace phd {

ThermalInfo LinuxThermalProvider::Read() {
  ThermalInfo info;
  info.notes = "Thermal placeholder until hwmon integration is added.";
  return info;
}

}  // namespace phd
