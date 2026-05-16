#include "platform/windows/windows_storage_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <array>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "platform/windows/windows_utils.hpp"
#include "platform/windows/wmi_utils.hpp"

namespace {

std::string NormalizeDriveType(UINT type) {
  switch (type) {
    case DRIVE_FIXED:
      return "fixed";
    case DRIVE_REMOVABLE:
      return "removable";
    case DRIVE_CDROM:
      return "optical";
    case DRIVE_REMOTE:
      return "network";
    default:
      return "unknown";
  }
}

std::unordered_map<std::string, phd::WmiRow> BuildLogicalDiskMap() {
  std::unordered_map<std::string, phd::WmiRow> disks;
  for (const auto& row : phd::ExecuteWmiQuery(
           L"SELECT DeviceID, VolumeName, DriveType, FreeSpace, Size, MediaType, Status FROM Win32_LogicalDisk")) {
    auto id_it = row.find("DeviceID");
    if (id_it != row.end() && !id_it->second.empty()) {
      disks[id_it->second] = row;
    }
  }
  return disks;
}

std::optional<int> ToGigabytes(ULONGLONG bytes) {
  return static_cast<int>(bytes / (1024ULL * 1024ULL * 1024ULL));
}

std::optional<int> ParseIntField(const phd::WmiRow& row, const std::string& key) {
  auto it = row.find(key);
  if (it == row.end() || it->second.empty()) {
    return std::nullopt;
  }

  try {
    return static_cast<int>(std::stoll(it->second));
  } catch (...) {
    return std::nullopt;
  }
}

}  // namespace

namespace phd {

std::vector<StorageDeviceInfo> WindowsStorageProvider::ReadAll() {
  std::vector<StorageDeviceInfo> devices;
  const auto logical_disks = BuildLogicalDiskMap();

  wchar_t drive_buffer[512]{};
  const DWORD length = GetLogicalDriveStringsW(
      static_cast<DWORD>(std::size(drive_buffer)), drive_buffer);
  if (length == 0) {
    return devices;
  }

  for (const wchar_t* cursor = drive_buffer; *cursor != L'\0'; cursor += wcslen(cursor) + 1) {
    const std::wstring drive_root(cursor);
    const std::string drive_id = Narrow(drive_root.substr(0, 2));
    const UINT drive_type = GetDriveTypeW(drive_root.c_str());

    ULARGE_INTEGER free_bytes{};
    ULARGE_INTEGER total_bytes{};
    if (!GetDiskFreeSpaceExW(drive_root.c_str(), &free_bytes, &total_bytes, nullptr)) {
      continue;
    }

    StorageDeviceInfo info;
    info.id = drive_id;
    info.name = drive_id;
    info.type = NormalizeDriveType(drive_type);
    info.free_space_gb = ToGigabytes(free_bytes.QuadPart);
    info.total_space_gb = ToGigabytes(total_bytes.QuadPart);

    const auto logical_it = logical_disks.find(drive_id);
    if (logical_it != logical_disks.end()) {
      const auto& row = logical_it->second;
      auto volume_name = row.find("VolumeName");
      if (volume_name != row.end() && !volume_name->second.empty()) {
        info.name = volume_name->second + " (" + drive_id + ")";
      }

      auto media_type = row.find("MediaType");
      if (media_type != row.end() && !media_type->second.empty()) {
        if (media_type->second.find("SSD") != std::string::npos) {
          info.type = "ssd";
        } else if (media_type->second.find("Fixed") != std::string::npos) {
          info.type = "hdd";
        }
      }

      auto status = row.find("Status");
      if (status != row.end() && !status->second.empty()) {
        info.health_percent = status->second == "OK" ? 100 : 65;
        if (status->second != "OK") {
          info.issues.push_back("WMI status reported " + status->second + ".");
        }
      }
    }

    if (info.free_space_gb.has_value() && *info.free_space_gb < 20) {
      info.issues.push_back("Low free space.");
    }

    devices.push_back(std::move(info));
  }

  return devices;
}

}  // namespace phd
