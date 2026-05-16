# PC Health Diagnostic Tool

A cross-platform desktop diagnostics application built with Flutter and native desktop bindings.

## Overview

`pc_health_diagnostic_tool` combines a Flutter UI with a shared native diagnostics core. The app provides:

- Quick and full system health scans
- Live performance and device monitoring
- Guided hardware and system tests
- Exportable diagnostic reports (JSON, text, HTML)
- Desktop support for Windows and Linux

## Architecture

The repository is organized into the following layers:

- `lib/` - Flutter application code
  - `main.dart` - App entry point and dependency wiring
  - `screens/` - UI screens and layout components
  - `services/` - Diagnostic loading, monitoring, and report export logic
  - `models/` - Data model definitions for diagnostics and reports
- `core/` - Native C++ diagnostic engine, modules, rules, and test orchestration
- `bridge/ffi/` - Native C++ export bindings for Dart FFI access
- `platform/` - Platform-specific factories and helpers for desktop support
- `windows/`, `linux/`, `macos/`, `ios/`, `android/` - Flutter platform integration targets

## Key Features

- `QuickScanReport` display with live monitoring updates
- Health score summary and prioritized issues
- Hardware status for battery, CPU, GPU, memory, storage, thermal, network, audio, display, camera, and input devices
- Guided tests with state restoration, polling, and event submission
- Report exports to local `reports/` directory
- Runtime diagnostics logging and driver issue summaries

## Running the App

### Prerequisites

- Flutter SDK matching the project environment (`sdk: ^3.11.5`)
- Desktop support enabled for Windows or Linux

### Setup

```bash
flutter pub get
flutter config --enable-windows-desktop
flutter config --enable-linux-desktop
```

### Run on Windows

```bash
flutter run -d windows
```

### Run on Linux

```bash
flutter run -d linux
```

## Report Output

Exported reports are written to the local `reports/` folder, including:

- `scan_report.json`
- `scan_report.txt`
- `scan_report.html`

## Notes

- Desktop diagnostics are only available on Windows and Linux.
- The app uses native bindings for diagnostic data, so the executable must run with platform support enabled.
- Guided tests and scanning behavior are backed by native JSON payloads from the core diagnostic engine.

## Extending the App

- Add new hardware providers or diagnostic rules in `core/modules/` and `core/rules/`
- Update the FFI surface in `bridge/ffi/exports.hpp` and `bridge/ffi/exports.cpp`
- Add new UI panels in `lib/screens/` and supporting widgets in `lib/widgets/`
- Adjust report generation templates in `lib/services/report_service.dart`

## Contact

This repository is intended for development and evaluation of PC health diagnostics in a Flutter desktop environment.
