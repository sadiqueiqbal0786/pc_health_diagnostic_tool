#pragma once

#include <vector>

#include "core/contracts/camera.hpp"

namespace phd {

class CameraModule {
 public:
  explicit CameraModule(ICameraProvider& provider) : provider_(provider) {}

  std::vector<CameraInfo> Scan() { return provider_.ReadAll(); }

 private:
  ICameraProvider& provider_;
};

}  // namespace phd
