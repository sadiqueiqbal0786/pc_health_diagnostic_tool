#include "platform/windows/windows_cpu_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <pdh.h>
#include <windows.h>

#include <optional>
#include <sstream>

#include "platform/windows/wmi_utils.hpp"

namespace phd {

namespace {

std::string ArchitectureName(WORD architecture) {
  switch (architecture) {
    case PROCESSOR_ARCHITECTURE_AMD64:
      return "x86_64";
    case PROCESSOR_ARCHITECTURE_ARM64:
      return "arm64";
    case PROCESSOR_ARCHITECTURE_INTEL:
      return "x86";
    default:
      return "unknown";
  }
}

std::optional<long> ReadCpuUsagePercent() {
  PDH_HQUERY query = nullptr;
  PDH_HCOUNTER counter = nullptr;
  if (PdhOpenQuery(nullptr, 0, &query) != ERROR_SUCCESS) {
    return std::nullopt;
  }

  const auto close_query = [&]() {
    if (query != nullptr) {
      PdhCloseQuery(query);
    }
  };

  if (PdhAddEnglishCounterW(query, L"\\Processor Information(_Total)\\% Processor Utility", 0, &counter) !=
      ERROR_SUCCESS) {
    close_query();
    return std::nullopt;
  }

  PdhCollectQueryData(query);
  Sleep(120);
  if (PdhCollectQueryData(query) != ERROR_SUCCESS) {
    close_query();
    return std::nullopt;
  }

  PDH_FMT_COUNTERVALUE value{};
  if (PdhGetFormattedCounterValue(counter, PDH_FMT_LONG, nullptr, &value) != ERROR_SUCCESS) {
    close_query();
    return std::nullopt;
  }

  close_query();
  return value.longValue;
}

}  // namespace

CpuInfo WindowsCpuProvider::Read() {
  SYSTEM_INFO system_info{};
  GetNativeSystemInfo(&system_info);

  CpuInfo info;
  info.logical_cores = static_cast<int>(system_info.dwNumberOfProcessors);
  info.provider = "windows-wmi+pdh";
  info.architecture = ArchitectureName(system_info.wProcessorArchitecture);

  std::ostringstream notes;
  const auto rows = ExecuteWmiQuery(
      L"SELECT Name, NumberOfLogicalProcessors, MaxClockSpeed FROM Win32_Processor");
  if (!rows.empty()) {
    const auto& row = rows.front();
    const auto logical = row.find("NumberOfLogicalProcessors");
    if (logical != row.end()) {
      try {
        info.logical_cores = std::stoi(logical->second);
      } catch (...) {
      }
    }
    const auto name = row.find("Name");
    if (name != row.end() && !name->second.empty()) {
      notes << name->second;
    }
    const auto clock = row.find("MaxClockSpeed");
    if (clock != row.end() && !clock->second.empty()) {
      if (notes.tellp() > 0) {
        notes << " | ";
      }
      notes << "max " << clock->second << " MHz";
    }
  }

  const auto usage = ReadCpuUsagePercent();
  if (usage.has_value()) {
    if (notes.tellp() > 0) {
      notes << " | ";
    }
    notes << "usage " << *usage << "%";
  }

  info.notes = notes.str().empty() ? "WMI query returned limited CPU details." : notes.str();
  return info;
}

}  // namespace phd
