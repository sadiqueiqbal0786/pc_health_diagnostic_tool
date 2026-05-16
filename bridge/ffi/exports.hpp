#pragma once

#include <cstdint>

#if defined(_WIN32)
#define PHD_EXPORT __declspec(dllexport)
#else
#define PHD_EXPORT __attribute__((visibility("default")))
#endif

extern "C" {

PHD_EXPORT const char* phd_get_quick_scan_json();
PHD_EXPORT const char* phd_run_full_scan_json();
PHD_EXPORT const char* phd_get_guided_test_catalog_json();
PHD_EXPORT const char* phd_start_test_json(const char* test_id);
PHD_EXPORT const char* phd_poll_test_json(const char* test_id);
PHD_EXPORT const char* phd_restore_test_json(const char* test_id);
PHD_EXPORT const char* phd_submit_test_event_json(const char* test_id, const char* event_name);
PHD_EXPORT void phd_free_string(const char* ptr);

}
