#pragma once

#include <vector>

#include "core/contracts/audio.hpp"
#include "core/contracts/camera.hpp"
#include "core/contracts/display.hpp"
#include "core/contracts/gpu.hpp"
#include "core/contracts/input.hpp"
#include "core/contracts/memory.hpp"
#include "core/contracts/network.hpp"

namespace phd {

std::vector<std::string> EvaluateSystemRules(
    const GpuInfo& gpu,
    const MemoryInfo& memory,
    const std::vector<NetworkAdapterInfo>& network,
    const std::vector<AudioDeviceInfo>& audio,
    const std::vector<DisplayInfo>& displays,
    const std::vector<CameraInfo>& cameras,
    const std::vector<InputDeviceInfo>& input);

}  // namespace phd
