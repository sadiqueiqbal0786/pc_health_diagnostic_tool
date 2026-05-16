#pragma once

#include <optional>
#include <sstream>
#include <string>

namespace phd {

inline std::string JsonEscape(const std::string& input) {
  std::string output;
  output.reserve(input.size());
  for (const char character : input) {
    switch (character) {
      case '\\':
        output += "\\\\";
        break;
      case '"':
        output += "\\\"";
        break;
      case '\n':
        output += "\\n";
        break;
      default:
        output += character;
        break;
    }
  }
  return output;
}

inline std::string JsonOptionalInt(std::optional<int> value) {
  return value.has_value() ? std::to_string(*value) : "null";
}

inline std::string JsonBool(bool value) {
  return value ? "true" : "false";
}

}  // namespace phd
