import 'dart:async';

import 'package:flutter_test/flutter_test.dart';
import 'package:pc_health_diagnostic_tool/models/diagnostic_models.dart';
import 'package:pc_health_diagnostic_tool/services/diagnostic_service.dart';
import 'package:pc_health_diagnostic_tool/services/monitoring_service.dart';

class _FakeDiagnosticService extends DiagnosticService {
  _FakeDiagnosticService(this._report);

  final QuickScanReport _report;
  int loadCount = 0;

  @override
  Future<QuickScanReport> loadQuickScan() async {
    loadCount += 1;
    return _report;
  }
}

void main() {
  test('MonitoringService emits quick scan samples', () async {
    final service = _FakeDiagnosticService(QuickScanReport.placeholder());
    final monitoring = MonitoringService(service);

    final completer = Completer<QuickScanReport>();
    final subscription = monitoring
        .start(interval: const Duration(milliseconds: 20))
        .listen((report) {
      if (!completer.isCompleted) {
        completer.complete(report);
      }
    });

    final report = await completer.future.timeout(const Duration(seconds: 1));
    expect(report.source, isNotEmpty);
    expect(service.loadCount, greaterThan(0));

    await subscription.cancel();
    await monitoring.dispose();
  });

  test('MonitoringService keeps bounded sample history', () async {
    final report = QuickScanReport.placeholder();
    final service = _FakeDiagnosticService(
      QuickScanReport(
        generatedAt: report.generatedAt,
        platform: report.platform,
        score: report.score,
        battery: report.battery,
        cpu: report.cpu,
        gpu: report.gpu,
        memory: report.memory,
        storage: report.storage,
        thermal: report.thermal,
        network: report.network,
        audio: report.audio,
        displays: report.displays,
        cameras: report.cameras,
        input: report.input,
        monitoring: const MonitoringConfig(
          intervalSeconds: 1,
          throttleOnBatterySaver: true,
          watch: <String>['battery'],
          maxSamples: 2,
        ),
        drivers: report.drivers,
        issues: report.issues,
        events: report.events,
        logs: report.logs,
        summary: report.summary,
        source: report.source,
      ),
    );
    final monitoring = MonitoringService(service);
    final subscription = monitoring
        .start(interval: const Duration(milliseconds: 10))
        .listen((_) {});

    await Future<void>.delayed(const Duration(milliseconds: 60));

    expect(monitoring.snapshotHistory().length, lessThanOrEqualTo(2));

    await subscription.cancel();
    await monitoring.dispose();
  });
}
