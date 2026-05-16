#include "shared/utils/session_store.hpp"

#include <cstdlib>
#include <fstream>
#include <sstream>

namespace phd {

SessionStore::SessionStore(std::string namespace_name)
    : namespace_name_(std::move(namespace_name)) {}

bool SessionStore::Save(const std::string& key, const std::string& payload) const {
  std::error_code error;
  std::filesystem::create_directories(BaseDirectory(), error);
  std::ofstream stream(PathFor(key), std::ios::binary | std::ios::trunc);
  if (!stream.is_open()) {
    return false;
  }
  stream << payload;
  return stream.good();
}

std::optional<std::string> SessionStore::Load(const std::string& key) const {
  std::ifstream stream(PathFor(key), std::ios::binary);
  if (!stream.is_open()) {
    return std::nullopt;
  }
  std::stringstream buffer;
  buffer << stream.rdbuf();
  return buffer.str();
}

void SessionStore::Remove(const std::string& key) const {
  std::error_code error;
  std::filesystem::remove(PathFor(key), error);
}

std::filesystem::path SessionStore::BaseDirectory() const {
#if defined(_WIN32)
  const char* appdata = std::getenv("LOCALAPPDATA");
  if (appdata != nullptr) {
    return std::filesystem::path(appdata) / "pc_health_diagnostic_tool" / namespace_name_;
  }
#endif
  return std::filesystem::temp_directory_path() / "pc_health_diagnostic_tool" / namespace_name_;
}

std::filesystem::path SessionStore::PathFor(const std::string& key) const {
  return BaseDirectory() / (key + ".json");
}

}  // namespace phd
