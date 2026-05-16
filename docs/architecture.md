# PC Health Diagnostics Architecture

This repository currently remains a Flutter desktop application at the root, with the native diagnostics stack added beside it:

- `core/`: contracts, modules, orchestrator, and rules
- `platform/`: Windows and Linux providers
- `bridge/ffi/`: exported C ABI used by Dart FFI
- `lib/`: Flutter UI, models, and FFI bindings

Milestone 1 currently includes:

- Quick-scan orchestration
- Battery provider for Windows and Linux
- CPU topology provider for Windows and Linux
- JSON-returning FFI bridge
- Flutter dashboard for native results

Next recommended steps:

1. Replace JSON string transport with typed structs or stream channels for long-lived updates.
2. Add polling and event propagation for battery and thermal changes.
3. Introduce unit tests for parser and rule behavior.
