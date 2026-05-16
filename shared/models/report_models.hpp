#pragma once

#include <string>

namespace phd {

struct ReportMetadata {
  std::string generated_at;
  std::string app_version = "0.1.0";
  std::string schema_version = "1";
};

}  // namespace phd
