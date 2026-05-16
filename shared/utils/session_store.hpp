#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace phd {

class SessionStore {
 public:
  explicit SessionStore(std::string namespace_name);

  bool Save(const std::string& key, const std::string& payload) const;
  std::optional<std::string> Load(const std::string& key) const;
  void Remove(const std::string& key) const;

 private:
  std::filesystem::path BaseDirectory() const;
  std::filesystem::path PathFor(const std::string& key) const;

  std::string namespace_name_;
};

}  // namespace phd
