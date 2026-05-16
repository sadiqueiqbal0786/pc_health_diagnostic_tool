#include "platform/factory.hpp"

#if defined(_WIN32)
#include "platform/windows/windows_audio_provider.hpp"
#include "platform/windows/windows_battery_provider.hpp"
#include "platform/windows/windows_camera_provider.hpp"
#include "platform/windows/windows_cpu_provider.hpp"
#include "platform/windows/windows_display_provider.hpp"
#include "platform/windows/windows_driver_provider.hpp"
#include "platform/windows/windows_gpu_provider.hpp"
#include "platform/windows/windows_input_provider.hpp"
#include "platform/windows/windows_memory_provider.hpp"
#include "platform/windows/windows_network_provider.hpp"
#include "platform/windows/windows_storage_provider.hpp"
#include "platform/windows/windows_thermal_provider.hpp"
#elif defined(__linux__)
#include "platform/linux/linux_audio_provider.hpp"
#include "platform/linux/linux_battery_provider.hpp"
#include "platform/linux/linux_camera_provider.hpp"
#include "platform/linux/linux_cpu_provider.hpp"
#include "platform/linux/linux_display_provider.hpp"
#include "platform/linux/linux_driver_provider.hpp"
#include "platform/linux/linux_gpu_provider.hpp"
#include "platform/linux/linux_input_provider.hpp"
#include "platform/linux/linux_memory_provider.hpp"
#include "platform/linux/linux_network_provider.hpp"
#include "platform/linux/linux_storage_provider.hpp"
#include "platform/linux/linux_thermal_provider.hpp"
#endif

namespace phd {

std::unique_ptr<IBatteryProvider> CreateBatteryProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsBatteryProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxBatteryProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<ICPUProvider> CreateCpuProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsCpuProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxCpuProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IGpuProvider> CreateGpuProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsGpuProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxGpuProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IMemoryProvider> CreateMemoryProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsMemoryProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxMemoryProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IStorageProvider> CreateStorageProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsStorageProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxStorageProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IThermalProvider> CreateThermalProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsThermalProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxThermalProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<INetworkProvider> CreateNetworkProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsNetworkProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxNetworkProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IAudioProvider> CreateAudioProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsAudioProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxAudioProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IDisplayProvider> CreateDisplayProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsDisplayProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxDisplayProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<ICameraProvider> CreateCameraProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsCameraProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxCameraProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IInputProvider> CreateInputProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsInputProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxInputProvider>();
#else
  return nullptr;
#endif
}

std::unique_ptr<IDriverProvider> CreateDriverProvider() {
#if defined(_WIN32)
  return std::make_unique<WindowsDriverProvider>();
#elif defined(__linux__)
  return std::make_unique<LinuxDriverProvider>();
#else
  return nullptr;
#endif
}

std::string CurrentPlatformName() {
#if defined(_WIN32)
  return "windows";
#elif defined(__linux__)
  return "linux";
#else
  return "unsupported";
#endif
}

}  // namespace phd
