import 'package:flutter_test/flutter_test.dart';
import 'package:pc_health_diagnostic_tool/models/diagnostic_models.dart';

void main() {
  test('QuickScanReport parses expanded Windows payload', () {
    const json = '''
{
  "generatedAt": "2026-04-22T18:00:00Z",
  "platform": "windows",
  "score": 88,
  "battery": {"available": true, "chargePercent": 85, "healthPercent": 91, "charging": true, "status": "Charging", "sourcePath": "winapi"},
  "cpu": {"logicalCores": 16, "architecture": "x86_64", "provider": "windows-wmi+pdh", "notes": "usage 12%"},
  "gpu": {"name": "NVIDIA", "vendor": "NVIDIA", "driverVersion": "551.0", "utilizationPercent": 19, "temperatureCelsius": null, "vramMb": 8192, "available": true},
  "memory": {"totalMb": 32768, "availableMb": 20480, "slotsUsed": 2, "speedMhz": 5600, "notes": "Enumerated via WMI"},
  "storage": [{"id": "C:", "name": "System (C:)", "type": "ssd", "healthPercent": 100, "temperatureCelsius": null, "freeSpaceGb": 200, "totalSpaceGb": 512}],
  "thermal": {"cpuTempCelsius": 54, "gpuTempCelsius": null, "fanRpm": 1800, "notes": "WMI"},
  "network": [{"name": "Wi-Fi", "type": "wireless", "connected": true, "notes": "DHCP enabled"}],
  "audio": [{"name": "Audio Output 1", "direction": "output", "defaultDevice": true, "notes": "Enumerated via WASAPI"}],
  "displays": [{"name": "Primary Monitor", "resolution": "1920x1080", "refreshHz": 144, "primary": true}],
  "cameras": [{"name": "Integrated Camera", "accessible": true, "notes": "Activated"}],
  "input": [{"name": "Keyboard", "type": "keyboard", "available": true}],
  "monitoring": {"intervalSeconds": 5, "throttleOnBatterySaver": true, "watch": ["battery", "temps", "adapter"], "maxSamples": 24},
  "drivers": {"healthy": true, "issues": []},
  "issues": ["Battery degradation detected."],
  "events": [{"category": "battery", "message": "Battery scan completed"}],
  "logs": [{"timestamp": "2026-04-22T18:00:00Z", "module": "battery", "severity": "INFO", "message": "Battery scan completed", "rawSource": "winapi"}],
  "summary": "Battery degradation detected.",
  "source": "native-ffi"
}
''';

    final report = QuickScanReport.fromJson(json);

    expect(report.platform, 'windows');
    expect(report.cpu.logicalCores, 16);
    expect(report.gpu.available, isTrue);
    expect(report.storage.single.id, 'C:');
    expect(report.monitoring.watch, contains('adapter'));
    expect(report.monitoring.maxSamples, 24);
    expect(report.logs.single.module, 'battery');
  });

  test('FullScanBundle parses expanded report formats', () {
    const json = '''
{
  "quickScan": {},
  "guidedTests": [],
  "reports": {
    "formats": ["json", "txt", "html"],
    "retention": "session-only",
    "security": {
      "telemetryDefault": false,
      "basicScansRequireAdmin": false,
      "advancedTestsRequireElevation": true
    }
  }
}
''';

    final bundle = FullScanBundle.fromJson(json);

    expect(bundle.reports.formats, contains('html'));
    expect(bundle.reports.security.advancedTestsRequireElevation, isTrue);
  });

  test('StartedTestSession parses live guided-test fields', () {
    const json = '''
{
  "testId": "charger_test",
  "statePath": "WAIT_FOR_PLUG",
  "status": "running",
  "nextInstruction": "Reconnect the charger.",
  "canCancel": true,
  "persistPartialResults": true,
  "completed": false,
  "failed": false,
  "history": ["Session started", "AC removed event detected"]
}
''';

    final session = StartedTestSession.fromJson(json);

    expect(session.testId, 'charger_test');
    expect(session.nextInstruction, contains('Reconnect'));
    expect(session.history.length, 2);
    expect(session.completed, isFalse);
  });
}
