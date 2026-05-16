#include "platform/windows/windows_memory_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <algorithm>
#include <string>

#include "platform/windows/wmi_utils.hpp"

namespace phd {

MemoryInfo WindowsMemoryProvider::Read() {
  MEMORYSTATUSEX memory_status{};
  memory_status.dwLength = sizeof(memory_status);

  MemoryInfo info;
  if (GlobalMemoryStatusEx(&memory_status)) {
    info.total_mb = static_cast<int>(memory_status.ullTotalPhys / (1024ULL * 1024ULL));
    info.available_mb = static_cast<int>(memory_status.ullAvailPhys / (1024ULL * 1024ULL));
  }

  const auto modules = ExecuteWmiQuery(
      L"SELECT Capacity, Speed, Manufacturer, PartNumber FROM Win32_PhysicalMemory");
  if (!modules.empty()) {
    info.slots_used = static_cast<int>(modules.size());
    int max_speed = 0;
    std::string first_module_note;

    for (const auto& row : modules) {
      auto speed_it = row.find("Speed");
      if (speed_it != row.end() && !speed_it->second.empty()) {
        try {
          max_speed = (std::max)(max_speed, std::stoi(speed_it->second));
        } catch (...) {
        }
      }

      if (first_module_note.empty()) {
        auto manufacturer = row.find("Manufacturer");
        auto part_number = row.find("PartNumber");
        if (manufacturer != row.end() && part_number != row.end()) {
          first_module_note = manufacturer->second + " " + part_number->second;
        }
      }
    }

    if (max_speed > 0) {
      info.speed_mhz = max_speed;
    }

    info.notes = first_module_note.empty()
                     ? "Physical memory enumerated via WMI."
                     : "Physical memory enumerated via WMI. Primary DIMM: " + first_module_note;
  } else {
    info.notes = "Memory totals from GlobalMemoryStatusEx; WMI module enumeration unavailable.";
  }

  return info;
}

}  // namespace phd
