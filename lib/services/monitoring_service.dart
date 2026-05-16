import 'dart:async';

import '../models/diagnostic_models.dart';
import 'diagnostic_service.dart';

class MonitoringService {
  MonitoringService(this._diagnosticService);

  final DiagnosticService _diagnosticService;
  Timer? _timer;
  bool _loading = false;
  final List<QuickScanReport> _history = <QuickScanReport>[];
  final StreamController<QuickScanReport> _controller =
      StreamController<QuickScanReport>.broadcast();

  Stream<QuickScanReport> start({Duration interval = const Duration(seconds: 5)}) {
    _timer?.cancel();
    unawaited(_emitSample());
    _timer = Timer.periodic(interval, (_) async {
      await _emitSample();
    });
    return _controller.stream;
  }

  List<QuickScanReport> snapshotHistory() => List<QuickScanReport>.unmodifiable(_history);

  Future<void> _emitSample() async {
    if (_loading || _controller.isClosed) {
      return;
    }
    _loading = true;
    try {
      final report = await _diagnosticService.loadQuickScan();
      _history.add(report);
      final maxSamples = report.monitoring.maxSamples;
      while (_history.length > maxSamples) {
        _history.removeAt(0);
      }
      if (!_controller.isClosed) {
        _controller.add(report);
      }
    } catch (error, stackTrace) {
      if (!_controller.isClosed) {
        _controller.addError(error, stackTrace);
      }
    } finally {
      _loading = false;
    }
  }

  void stop() {
    _timer?.cancel();
    _timer = null;
  }

  Future<void> dispose() async {
    stop();
    await _controller.close();
  }
}
