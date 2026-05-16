#pragma once

#include "core/contracts/display.hpp"

namespace phd {

class LinuxDisplayProvider : public IDisplayProvider {
 public:
  std::vector<DisplayInfo> ReadAll() override;
};

}  // namespace phd
