#pragma once

#include <memory>
#include <string>
#include <vector>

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

struct QuickScanReport {
  std::string generated_at;
  std::string platform;
  int score = 0;
  BatteryInfo battery;
  CpuInfo cpu;
  GpuInfo gpu;
  MemoryInfo memory;
  std::vector<StorageDeviceInfo> storage;
  ThermalInfo thermal;
  std::vector<NetworkAdapterInfo> network;
  std::vector<AudioDeviceInfo> audio;
  std::vector<DisplayInfo> displays;
  std::vector<CameraInfo> cameras;
  std::vector<InputDeviceInfo> input;
  DriverScan drivers;
  std::vector<std::string> issues;
  std::string summary;
  std::string source = "native";
};

class QuickScanOrchestrator {
 public:
  QuickScanOrchestrator();
  std::string RunQuickScanJson() const;
  std::string RunFullScanJson() const;
  std::string GuidedTestCatalogJson() const;
  std::string StartGuidedTest(const std::string& test_id) const;
  std::string PollGuidedTest(const std::string& test_id) const;
  std::string RestoreGuidedTest(const std::string& test_id) const;
  std::string SubmitGuidedTestEvent(const std::string& test_id, const std::string& event_name) const;

 private:
  std::unique_ptr<IBatteryProvider> battery_provider_;
  std::unique_ptr<ICPUProvider> cpu_provider_;
  std::unique_ptr<IGpuProvider> gpu_provider_;
  std::unique_ptr<IMemoryProvider> memory_provider_;
  std::unique_ptr<IStorageProvider> storage_provider_;
  std::unique_ptr<IThermalProvider> thermal_provider_;
  std::unique_ptr<INetworkProvider> network_provider_;
  std::unique_ptr<IAudioProvider> audio_provider_;
  std::unique_ptr<IDisplayProvider> display_provider_;
  std::unique_ptr<ICameraProvider> camera_provider_;
  std::unique_ptr<IInputProvider> input_provider_;
  std::unique_ptr<IDriverProvider> driver_provider_;
};

}  // namespace phd
