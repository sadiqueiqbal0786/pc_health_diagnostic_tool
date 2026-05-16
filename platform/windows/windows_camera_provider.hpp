#pragma once

#include "core/contracts/camera.hpp"

namespace phd {

class WindowsCameraProvider : public ICameraProvider {
 public:
  std::vector<CameraInfo> ReadAll() override;
};

}  // namespace phd
