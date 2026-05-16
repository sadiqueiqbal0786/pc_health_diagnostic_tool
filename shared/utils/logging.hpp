#pragma once

#include <string>
#include <vector>

namespace phd {

struct LogEntry {
  std::string timestamp;
  std::string module;
  std::string severity;
  std::string message;
  std::string raw_source;
};

class Logger {
 public:
  void Debug(const std::string& module, const std::string& message, const std::string& raw_source);
  void Info(const std::string& module, const std::string& message, const std::string& raw_source);
  void Warn(const std::string& module, const std::string& message, const std::string& raw_source);
  const std::vector<LogEntry>& Entries() const;

 private:
  void Push(
      const std::string& severity,
      const std::string& module,
      const std::string& message,
      const std::string& raw_source);

  std::vector<LogEntry> entries_;
};

}  // namespace phd
