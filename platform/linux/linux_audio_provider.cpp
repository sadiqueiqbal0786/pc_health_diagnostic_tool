#include "platform/linux/linux_audio_provider.hpp"

namespace phd {

std::vector<AudioDeviceInfo> LinuxAudioProvider::ReadAll() {
  return {{"Default Speaker", "output", true, "Placeholder ALSA/PulseAudio device"}};
}

}  // namespace phd
