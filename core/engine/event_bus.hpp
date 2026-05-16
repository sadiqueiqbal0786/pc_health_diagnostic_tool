#pragma once

#include <string>
#include <vector>

namespace phd {

struct DiagnosticEvent {
  std::string category;
  std::string message;
};

class EventBus {
 public:
  void Emit(DiagnosticEvent event);
  const std::vector<DiagnosticEvent>& Snapshot() const;

 private:
  std::vector<DiagnosticEvent> events_;
};

}  // namespace phd
