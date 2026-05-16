#pragma once

#include <vector>

#include "core/contracts/display.hpp"

namespace phd {

class DisplayModule {
 public:
  explicit DisplayModule(IDisplayProvider& provider) : provider_(provider) {}

  std::vector<DisplayInfo> Scan() { return provider_.ReadAll(); }

 private:
  IDisplayProvider& provider_;
};

}  // namespace phd
