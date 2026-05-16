#pragma once

#include <filesystem>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>

namespace phd {

inline std::optional<std::string> ReadTrimmedFile(const std::filesystem::path& path) {
  std::ifstream stream(path);
  if (!stream.is_open()) {
    return std::nullopt;
  }

  std::stringstream buffer;
  buffer << stream.rdbuf();
  auto value = buffer.str();
  while (!value.empty() && (value.back() == '\n' || value.back() == '\r' || value.back() == ' ')) {
    value.pop_back();
  }
  return value;
}

inline std::optional<int> ParseInt(const std::optional<std::string>& value) {
  if (!value.has_value() || value->empty()) {
    return std::nullopt;
  }

  try {
    return std::stoi(*value);
  } catch (...) {
    return std::nullopt;
  }
}

}  // namespace phd
