#pragma once

#include <vector>

#include "core/contracts/battery.hpp"
#include "core/contracts/driver.hpp"
#include "core/contracts/storage.hpp"
#include "core/contracts/thermal.hpp"

namespace phd {

int ComputeHealthScore(
    const BatteryInfo& battery,
    const std::vector<StorageDeviceInfo>& storage,
    const ThermalInfo& thermal,
    const DriverScan& driver_scan,
    const std::vector<std::string>& issues);

}  // namespace phd
