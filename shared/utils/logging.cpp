#include "shared/utils/logging.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace {

std::string TimestampUtcNow() {
  const auto now = std::chrono::system_clock::now();
  const auto time = std::chrono::system_clock::to_time_t(now);
  std::tm tm_value{};
#if defined(_WIN32)
  gmtime_s(&tm_value, &time);
#else
  gmtime_r(&time, &tm_value);
#endif
  std::ostringstream stream;
  stream << std::put_time(&tm_value, "%Y-%m-%dT%H:%M:%SZ");
  return stream.str();
}

}  // namespace

namespace phd {

void Logger::Debug(
    const std::string& module,
    const std::string& message,
    const std::string& raw_source) {
  Push("DEBUG", module, message, raw_source);
}

void Logger::Info(
    const std::string& module,
    const std::string& message,
    const std::string& raw_source) {
  Push("INFO", module, message, raw_source);
}

void Logger::Warn(
    const std::string& module,
    const std::string& message,
    const std::string& raw_source) {
  Push("WARN", module, message, raw_source);
}

const std::vector<LogEntry>& Logger::Entries() const {
  return entries_;
}

void Logger::Push(
    const std::string& severity,
    const std::string& module,
    const std::string& message,
    const std::string& raw_source) {
  entries_.push_back({TimestampUtcNow(), module, severity, message, raw_source});
}

}  // namespace phd
