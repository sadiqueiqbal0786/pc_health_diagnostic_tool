#include "core/engine/event_bus.hpp"

#include <utility>

namespace phd {

void EventBus::Emit(DiagnosticEvent event) {
  events_.push_back(std::move(event));
}

const std::vector<DiagnosticEvent>& EventBus::Snapshot() const {
  return events_;
}

}  // namespace phd
