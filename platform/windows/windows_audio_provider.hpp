#pragma once

#include "core/contracts/audio.hpp"

namespace phd {

class WindowsAudioProvider : public IAudioProvider {
 public:
  std::vector<AudioDeviceInfo> ReadAll() override;
};

}  // namespace phd
