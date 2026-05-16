#include "bridge/ffi/exports.hpp"

#include <cstdlib>
#include <cstring>
#include <exception>
#include <string>

#include "core/engine/orchestrator.hpp"

namespace {

const char* DuplicateCString(const std::string& value) {
  auto* buffer = static_cast<char*>(std::malloc(value.size() + 1));
  if (buffer == nullptr) {
    return nullptr;
  }

  std::memcpy(buffer, value.c_str(), value.size() + 1);
  return buffer;
}

}  // namespace

const char* phd_get_quick_scan_json() {
  try {
    const auto payload = phd::QuickScanOrchestrator{}.RunQuickScanJson();
    return DuplicateCString(payload);
  } catch (const std::exception& exception) {
    return DuplicateCString(
        std::string{"{\"summary\":\"Native exception\",\"issues\":[\""} +
        exception.what() + "\"],\"score\":0}");
  } catch (...) {
    return DuplicateCString(
        "{\"summary\":\"Unknown native exception\",\"issues\":[\"Unhandled failure\"],\"score\":0}");
  }
}

const char* phd_run_full_scan_json() {
  try {
    return DuplicateCString(phd::QuickScanOrchestrator{}.RunFullScanJson());
  } catch (...) {
    return DuplicateCString("{\"error\":\"full scan failed\"}");
  }
}

const char* phd_get_guided_test_catalog_json() {
  try {
    return DuplicateCString(phd::QuickScanOrchestrator{}.GuidedTestCatalogJson());
  } catch (...) {
    return DuplicateCString("[]");
  }
}

const char* phd_start_test_json(const char* test_id) {
  try {
    return DuplicateCString(
        phd::QuickScanOrchestrator{}.StartGuidedTest(test_id == nullptr ? "" : test_id));
  } catch (...) {
    return DuplicateCString("{\"status\":\"failed\"}");
  }
}

const char* phd_poll_test_json(const char* test_id) {
  try {
    return DuplicateCString(
        phd::QuickScanOrchestrator{}.PollGuidedTest(test_id == nullptr ? "" : test_id));
  } catch (...) {
    return DuplicateCString("{\"status\":\"failed\"}");
  }
}

const char* phd_restore_test_json(const char* test_id) {
  try {
    return DuplicateCString(
        phd::QuickScanOrchestrator{}.RestoreGuidedTest(test_id == nullptr ? "" : test_id));
  } catch (...) {
    return DuplicateCString("{\"status\":\"failed\"}");
  }
}

const char* phd_submit_test_event_json(const char* test_id, const char* event_name) {
  try {
    return DuplicateCString(phd::QuickScanOrchestrator{}.SubmitGuidedTestEvent(
        test_id == nullptr ? "" : test_id, event_name == nullptr ? "" : event_name));
  } catch (...) {
    return DuplicateCString("{\"status\":\"failed\"}");
  }
}

void phd_free_string(const char* ptr) {
  std::free(const_cast<char*>(ptr));
}
