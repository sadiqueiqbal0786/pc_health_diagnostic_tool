#pragma once

#include <string>
#include <vector>

namespace phd {

struct AudioDeviceInfo {
  std::string name;
  std::string direction;
  bool default_device = false;
  std::string notes;
};

class IAudioProvider {
 public:
  virtual ~IAudioProvider() = default;
  virtual std::vector<AudioDeviceInfo> ReadAll() = 0;
};

}  // namespace phd
