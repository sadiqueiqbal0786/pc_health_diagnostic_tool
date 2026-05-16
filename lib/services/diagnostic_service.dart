import 'dart:async';
import 'dart:io';

import '../ffi/native_bindings.dart';
import '../models/diagnostic_models.dart';

class DiagnosticService {
  DiagnosticService();

  NativeBindings? _bindings;

  Future<QuickScanReport> loadQuickScan() async {
    final rawJson = await _runNative(_bindingsOrLoad().getQuickScanJson);
    return QuickScanReport.fromJson(rawJson);
  }

  Future<FullScanBundle> loadFullScan() async {
    final rawJson = await _runNative(_bindingsOrLoad().runFullScanJson);
    return FullScanBundle.fromJson(rawJson);
  }

  Future<List<GuidedTestDefinition>> loadGuidedTests() async {
    try {
      final rawJson = await _runNative(_bindingsOrLoad().getGuidedTestCatalogJson);
      final bundle = FullScanBundle.fromJson(
        '{"quickScan":{},"guidedTests":$rawJson,"reports":{}}',
      );
      return bundle.guidedTests;
    } catch (_) {
      return const <GuidedTestDefinition>[];
    }
  }

  Future<StartedTestSession> startTest(String testId) async {
    try {
      final rawJson = await _runNative(() => _bindingsOrLoad().startTestJson(testId));
      return StartedTestSession.fromJson(rawJson);
    } catch (_) {
      return const StartedTestSession(
        testId: '',
        statePath: 'INIT->FAILED',
        status: 'failed',
        nextInstruction: 'Unable to start guided test.',
        canCancel: false,
        persistPartialResults: false,
        completed: false,
        failed: true,
        history: <String>[],
      );
    }
  }

  Future<StartedTestSession> pollTest(String testId) async {
    try {
      final rawJson = await _runNative(() => _bindingsOrLoad().pollTestJson(testId));
      return StartedTestSession.fromJson(rawJson);
    } catch (_) {
      return const StartedTestSession(
        testId: '',
        statePath: 'FAILED',
        status: 'failed',
        nextInstruction: 'Unable to poll guided test.',
        canCancel: false,
        persistPartialResults: false,
        completed: false,
        failed: true,
        history: <String>[],
      );
    }
  }

  Future<StartedTestSession> restoreTest(String testId) async {
    try {
      final rawJson = await _runNative(() => _bindingsOrLoad().restoreTestJson(testId));
      return StartedTestSession.fromJson(rawJson);
    } catch (_) {
      return const StartedTestSession(
        testId: '',
        statePath: '',
        status: 'missing',
        nextInstruction: 'Unable to restore guided test.',
        canCancel: false,
        persistPartialResults: false,
        completed: false,
        failed: false,
        history: <String>[],
      );
    }
  }

  Future<StartedTestSession> submitTestEvent(String testId, String eventName) async {
    try {
      final rawJson = await _runNative(
        () => _bindingsOrLoad().submitTestEventJson(testId, eventName),
      );
      return StartedTestSession.fromJson(rawJson);
    } catch (_) {
      return const StartedTestSession(
        testId: '',
        statePath: 'FAILED',
        status: 'failed',
        nextInstruction: 'Unable to submit guided test event.',
        canCancel: false,
        persistPartialResults: false,
        completed: false,
        failed: true,
        history: <String>[],
      );
    }
  }

  NativeBindings _bindingsOrLoad() {
    if (!Platform.isWindows && !Platform.isLinux) {
      throw UnsupportedError('Desktop diagnostics are only available on Windows and Linux.');
    }

    _bindings ??= NativeBindings.load();
    return _bindings!;
  }

  Future<T> _runNative<T>(T Function() action) async {
    return Future<T>.delayed(const Duration(milliseconds: 80), action);
  }
}
