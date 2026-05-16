#include "core/engine/scheduler.hpp"

#include <utility>

namespace phd {

void Scheduler::Add(ScheduledTask task) {
  tasks_.push_back(std::move(task));
}

void Scheduler::RunAll() {
  for (auto& task : tasks_) {
    task.run();
  }
}

}  // namespace phd
