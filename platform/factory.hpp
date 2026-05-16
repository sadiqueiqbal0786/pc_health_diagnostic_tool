#pragma once

#include <memory>
#include <string>

#include "core/contracts/battery.hpp"
#include "core/contracts/cpu.hpp"
#include "core/contracts/audio.hpp"
#include "core/contracts/camera.hpp"
#include "core/contracts/display.hpp"
#include "core/contracts/driver.hpp"
#include "core/contracts/gpu.hpp"
#include "core/contracts/input.hpp"
#include "core/contracts/memory.hpp"
#include "core/contracts/network.hpp"
#include "core/contracts/storage.hpp"
#include "core/contracts/thermal.hpp"

namespace phd {

std::unique_ptr<IBatteryProvider> CreateBatteryProvider();
std::unique_ptr<ICPUProvider> CreateCpuProvider();
std::unique_ptr<IGpuProvider> CreateGpuProvider();
std::unique_ptr<IMemoryProvider> CreateMemoryProvider();
std::unique_ptr<IStorageProvider> CreateStorageProvider();
std::unique_ptr<IThermalProvider> CreateThermalProvider();
std::unique_ptr<INetworkProvider> CreateNetworkProvider();
std::unique_ptr<IAudioProvider> CreateAudioProvider();
std::unique_ptr<IDisplayProvider> CreateDisplayProvider();
std::unique_ptr<ICameraProvider> CreateCameraProvider();
std::unique_ptr<IInputProvider> CreateInputProvider();
std::unique_ptr<IDriverProvider> CreateDriverProvider();
std::string CurrentPlatformName();

}  // namespace phd
