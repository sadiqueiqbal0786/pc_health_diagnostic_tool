#pragma once

#include "core/contracts/display.hpp"

namespace phd {

class WindowsDisplayProvider : public IDisplayProvider {
 public:
  std::vector<DisplayInfo> ReadAll() override;
};

}  // namespace phd
