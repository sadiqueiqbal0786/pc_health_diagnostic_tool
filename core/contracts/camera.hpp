#pragma once

#include <string>
#include <vector>

namespace phd {

struct CameraInfo {
  std::string name;
  bool accessible = false;
  std::string notes;
};

class ICameraProvider {
 public:
  virtual ~ICameraProvider() = default;
  virtual std::vector<CameraInfo> ReadAll() = 0;
};

}  // namespace phd
