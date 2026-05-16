#pragma once

#include <functional>
#include <string>
#include <vector>

namespace phd {

struct ScheduledTask {
  std::string id;
  std::function<void()> run;
};

class Scheduler {
 public:
  void Add(ScheduledTask task);
  void RunAll();

 private:
  std::vector<ScheduledTask> tasks_;
};

}  // namespace phd
