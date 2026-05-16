#include "platform/windows/windows_gpu_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <pdh.h>
#include <pdhmsg.h>

#include <cstddef>
#include <optional>
#include <vector>

#include "platform/windows/wmi_utils.hpp"

namespace phd {

namespace {

std::optional<int> ReadGpuUtilizationPercent() {
  PDH_HQUERY query = nullptr;
  PDH_HCOUNTER counter = nullptr;
  if (PdhOpenQuery(nullptr, 0, &query) != ERROR_SUCCESS) {
    return std::nullopt;
  }

  if (PdhAddEnglishCounterW(
          query, L"\\GPU Engine(*)\\Utilization Percentage", 0, &counter) != ERROR_SUCCESS) {
    PdhCloseQuery(query);
    return std::nullopt;
  }

  PdhCollectQueryData(query);
  Sleep(120);
  if (PdhCollectQueryData(query) != ERROR_SUCCESS) {
    PdhCloseQuery(query);
    return std::nullopt;
  }

  DWORD item_count = 0;
  DWORD buffer_size = 0;
  if (PdhGetFormattedCounterArrayW(
          counter, PDH_FMT_DOUBLE, &buffer_size, &item_count, nullptr) != PDH_MORE_DATA) {
    PdhCloseQuery(query);
    return std::nullopt;
  }

  std::vector<std::byte> buffer(buffer_size);
  auto* items = reinterpret_cast<PPDH_FMT_COUNTERVALUE_ITEM_W>(buffer.data());
  if (PdhGetFormattedCounterArrayW(
          counter, PDH_FMT_DOUBLE, &buffer_size, &item_count, items) != ERROR_SUCCESS) {
    PdhCloseQuery(query);
    return std::nullopt;
  }

  double total = 0.0;
  for (DWORD index = 0; index < item_count; ++index) {
    total += items[index].FmtValue.doubleValue;
  }

  PdhCloseQuery(query);
  return static_cast<int>(total);
}

}  // namespace

GpuInfo WindowsGpuProvider::Read() {
  GpuInfo info;
  info.driver_version = "wddm";

  const auto rows = ExecuteWmiQuery(
      L"SELECT Name, AdapterCompatibility, DriverVersion, AdapterRAM FROM Win32_VideoController");
  if (rows.empty()) {
    info.name = "Windows GPU";
    return info;
  }

  const auto& row = rows.front();
  const auto name = row.find("Name");
  const auto vendor = row.find("AdapterCompatibility");
  const auto driver = row.find("DriverVersion");
  const auto ram = row.find("AdapterRAM");

  if (name != row.end() && !name->second.empty()) {
    info.name = name->second;
  }
  if (vendor != row.end() && !vendor->second.empty()) {
    info.vendor = vendor->second;
  }
  if (driver != row.end() && !driver->second.empty()) {
    info.driver_version = driver->second;
  }
  if (ram != row.end() && !ram->second.empty()) {
    try {
      info.vram_mb = static_cast<int>(std::stoll(ram->second) / (1024 * 1024));
    } catch (...) {
    }
  }

  info.available = true;
  info.utilization_percent = ReadGpuUtilizationPercent();
  return info;
}

}  // namespace phd
