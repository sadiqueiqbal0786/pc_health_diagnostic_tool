#pragma once

#include <vector>

#include "core/contracts/audio.hpp"

namespace phd {

class AudioModule {
 public:
  explicit AudioModule(IAudioProvider& provider) : provider_(provider) {}

  std::vector<AudioDeviceInfo> Scan() { return provider_.ReadAll(); }

 private:
  IAudioProvider& provider_;
};

}  // namespace phd
