get_filename_component(PHD_REPO_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)

set(PC_HEALTH_NATIVE_SOURCES
  "${PHD_REPO_ROOT}/bridge/ffi/exports.cpp"
  "${PHD_REPO_ROOT}/core/engine/orchestrator.cpp"
  "${PHD_REPO_ROOT}/core/engine/event_bus.cpp"
  "${PHD_REPO_ROOT}/core/engine/scheduler.cpp"
  "${PHD_REPO_ROOT}/core/rules/battery_rules.cpp"
  "${PHD_REPO_ROOT}/core/rules/score_engine.cpp"
  "${PHD_REPO_ROOT}/core/rules/storage_rules.cpp"
  "${PHD_REPO_ROOT}/core/rules/system_rules.cpp"
  "${PHD_REPO_ROOT}/core/rules/thermal_rules.cpp"
  "${PHD_REPO_ROOT}/core/tests/guided_test_engine.cpp"
  "${PHD_REPO_ROOT}/platform/factory.cpp"
  "${PHD_REPO_ROOT}/shared/utils/session_store.cpp"
  "${PHD_REPO_ROOT}/shared/utils/logging.cpp"
)

if(WIN32)
  list(APPEND PC_HEALTH_NATIVE_SOURCES
    "${PHD_REPO_ROOT}/platform/windows/windows_battery_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_cpu_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_gpu_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_memory_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_storage_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_thermal_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_network_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_audio_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_display_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_camera_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_input_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_driver_provider.cpp"
    "${PHD_REPO_ROOT}/platform/windows/windows_utils.cpp"
    "${PHD_REPO_ROOT}/platform/windows/wmi_utils.cpp"
  )
elseif(UNIX AND NOT APPLE)
  list(APPEND PC_HEALTH_NATIVE_SOURCES
    "${PHD_REPO_ROOT}/platform/linux/linux_battery_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_cpu_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_gpu_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_memory_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_storage_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_thermal_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_network_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_audio_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_display_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_camera_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_input_provider.cpp"
    "${PHD_REPO_ROOT}/platform/linux/linux_driver_provider.cpp"
  )
endif()

add_library(pc_health_native SHARED ${PC_HEALTH_NATIVE_SOURCES})
target_include_directories(pc_health_native PUBLIC "${PHD_REPO_ROOT}")
target_compile_features(pc_health_native PUBLIC cxx_std_20)

if(WIN32)
  target_compile_options(pc_health_native PRIVATE /EHsc)
  target_link_libraries(pc_health_native PRIVATE
    pdh
    wbemuuid
    setupapi
    cfgmgr32
    ole32
    oleaut32
    mmdevapi
    propsys
    mf
    mfplat
    mfuuid
  )
endif()
