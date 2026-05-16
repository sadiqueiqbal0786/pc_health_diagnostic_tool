#include "platform/linux/linux_battery_provider.hpp"

#include <filesystem>

#include "shared/utils/file_utils.hpp"

namespace {

std::optional<int> ComputeHealthPercent(
    const std::optional<int>& full_now,
    const std::optional<int>& full_design) {
  if (!full_now.has_value() || !full_design.has_value() || *full_design <= 0) {
    return std::nullopt;
  }
  return (*full_now * 100) / *full_design;
}

}  // namespace

namespace phd {

BatteryInfo LinuxBatteryProvider::Read() {
  const std::filesystem::path power_supply_root{"/sys/class/power_supply"};
  if (!std::filesystem::exists(power_supply_root)) {
    return {};
  }

  for (const auto& entry : std::filesystem::directory_iterator(power_supply_root)) {
    const auto type = ReadTrimmedFile(entry.path() / "type");
    if (!type.has_value() || *type != "Battery") {
      continue;
    }

    BatteryInfo battery;
    battery.available = true;
    battery.source_path = entry.path().string();
    battery.charge_percent = ParseInt(ReadTrimmedFile(entry.path() / "capacity"));

    const auto status = ReadTrimmedFile(entry.path() / "status");
    if (status.has_value()) {
      battery.status = *status;
      battery.charging = *status == "Charging";
    } else {
      battery.status = "Unknown";
    }

    const auto energy_full = ParseInt(ReadTrimmedFile(entry.path() / "energy_full"));
    const auto energy_full_design = ParseInt(ReadTrimmedFile(entry.path() / "energy_full_design"));
    const auto charge_full = ParseInt(ReadTrimmedFile(entry.path() / "charge_full"));
    const auto charge_full_design = ParseInt(ReadTrimmedFile(entry.path() / "charge_full_design"));

    battery.health_percent = ComputeHealthPercent(energy_full, energy_full_design);
    if (!battery.health_percent.has_value()) {
      battery.health_percent = ComputeHealthPercent(charge_full, charge_full_design);
    }

    return battery;
  }

  return {};
}

}  // namespace phd
