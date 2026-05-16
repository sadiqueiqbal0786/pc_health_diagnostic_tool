#include "platform/windows/windows_driver_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cfgmgr32.h>
#include <setupapi.h>

#include <string>
#include <vector>

#include "platform/windows/windows_utils.hpp"

#pragma comment(lib, "setupapi.lib")

namespace phd {

namespace {

std::string ProblemCodeMessage(ULONG problem) {
  switch (problem) {
    case CM_PROB_NOT_CONFIGURED:
      return "Device is not configured correctly.";
    case CM_PROB_DEVLOADER_FAILED:
      return "Device loader failed.";
    case CM_PROB_OUT_OF_MEMORY:
      return "System reported insufficient memory for this device.";
    case CM_PROB_FAILED_START:
      return "Device failed to start.";
    case CM_PROB_NORMAL_CONFLICT:
      return "Device resource conflict detected.";
    case CM_PROB_DISABLED:
      return "Device is disabled.";
    case CM_PROB_HARDWARE_DISABLED:
      return "Hardware is disabled.";
    case CM_PROB_NEED_RESTART:
      return "Device requires restart to complete setup.";
    case CM_PROB_DRIVER_FAILED_LOAD:
      return "Driver failed to load.";
    case CM_PROB_DRIVER_SERVICE_KEY_INVALID:
      return "Driver service configuration is invalid.";
    case CM_PROB_TRANSLATION_FAILED:
      return "Resource translation failed.";
    case CM_PROB_NO_SOFTCONFIG:
      return "No software configuration is available.";
    case CM_PROB_BIOS_TABLE:
      return "BIOS reported invalid device configuration.";
    case CM_PROB_IRQ_TRANSLATION_FAILED:
      return "IRQ translation failed.";
    case CM_PROB_FAILED_INSTALL:
      return "Driver installation failed.";
    case CM_PROB_PHANTOM:
      return "Device appears to be phantom or disconnected.";
    default:
      return "Device reports a SetupAPI/Configuration Manager problem code.";
  }
}

}  // namespace

DriverScan WindowsDriverProvider::Read() {
  DriverScan scan;

  HDEVINFO device_info_set =
      SetupDiGetClassDevsW(nullptr, nullptr, nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
  if (device_info_set == INVALID_HANDLE_VALUE) {
    return scan;
  }

  for (DWORD index = 0;; ++index) {
    SP_DEVINFO_DATA device_info{};
    device_info.cbSize = sizeof(device_info);
    if (!SetupDiEnumDeviceInfo(device_info_set, index, &device_info)) {
      break;
    }

    ULONG status = 0;
    ULONG problem = 0;
    if (CM_Get_DevNode_Status(&status, &problem, device_info.DevInst, 0) != CR_SUCCESS) {
      continue;
    }

    if (problem == 0 && (status & DN_STARTED) != 0) {
      continue;
    }

    wchar_t buffer[512]{};
    std::string device_name = "Unknown device";
    if (SetupDiGetDeviceRegistryPropertyW(
            device_info_set,
            &device_info,
            SPDRP_FRIENDLYNAME,
            nullptr,
            reinterpret_cast<PBYTE>(buffer),
            sizeof(buffer),
            nullptr) ||
        SetupDiGetDeviceRegistryPropertyW(
            device_info_set,
            &device_info,
            SPDRP_DEVICEDESC,
            nullptr,
            reinterpret_cast<PBYTE>(buffer),
            sizeof(buffer),
            nullptr)) {
      device_name = Narrow(buffer);
    }

    scan.healthy = false;
    scan.issues.push_back(
        {device_name,
         problem != 0 ? "error" : "warn",
         problem != 0 ? ProblemCodeMessage(problem) : "Device is present but not started."});
  }

  SetupDiDestroyDeviceInfoList(device_info_set);
  return scan;
}

}  // namespace phd
