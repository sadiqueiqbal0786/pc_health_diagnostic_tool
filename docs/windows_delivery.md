# Windows Delivery Notes

## Current Windows Status

- Native diagnostics library builds in the narrow CMake loop.
- Flutter desktop build may still be affected by local environment permission issues around `flutter.bat assemble`.
- Windows providers now include real API-backed implementations for CPU, GPU, memory, display, audio, camera, network, drivers, storage, and input, with varying depth depending on what each machine exposes.

## Installer

An Inno Setup script is provided at `scripts/windows/create_installer.iss`.

Suggested workflow:

1. Build the Windows app in debug or release mode.
2. Open the `.iss` file in Inno Setup Compiler.
3. Produce a setup executable from the generated build folder.

## Known Limits

- SMART and NVMe telemetry are still best-effort and not vendor-specific.
- Thermal/fan readings depend heavily on firmware/WMI exposure.
- Flutter assemble permission issues are environmental and should be handled outside the repo.
