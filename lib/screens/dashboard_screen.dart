import 'dart:async';
import 'dart:io';

import 'package:flutter/material.dart';

import '../models/diagnostic_models.dart';
import '../services/monitoring_service.dart';
import '../services/report_service.dart';
import '../widgets/section_panel.dart';
import '../widgets/stat_card.dart';

class DashboardScreen extends StatefulWidget {
  const DashboardScreen({
    required this.loader,
    required this.monitoringStream,
    required this.monitoringService,
    required this.onStartTest,
    required this.onPollTest,
    required this.onRestoreTest,
    required this.onSubmitTestEvent,
    super.key,
  });

  final Future<FullScanBundle> Function() loader;
  final Stream<QuickScanReport> monitoringStream;
  final MonitoringService monitoringService;
  final Future<StartedTestSession> Function(String testId) onStartTest;
  final Future<StartedTestSession> Function(String testId) onPollTest;
  final Future<StartedTestSession> Function(String testId) onRestoreTest;
  final Future<StartedTestSession> Function(String testId, String eventName) onSubmitTestEvent;

  @override
  State<DashboardScreen> createState() => _DashboardScreenState();
}

class _DashboardScreenState extends State<DashboardScreen> {
  late Future<FullScanBundle> _future;
  final ReportService _reportService = ReportService();
  String? _reportMessage;
  StartedTestSession? _activeSession;
  QuickScanReport? _liveReport;
  Timer? _pollTimer;
  StreamSubscription<QuickScanReport>? _monitoringSubscription;

  @override
  void initState() {
    super.initState();
    _future = _loadBundle();
    _monitoringSubscription = widget.monitoringStream.listen(
      (report) {
        if (!mounted) {
          return;
        }
        setState(() {
          _liveReport = report;
        });
      },
      onError: (Object error) {
        if (!mounted) {
          return;
        }
        setState(() {
          _reportMessage = 'Live monitoring error: $error';
        });
      },
    );
  }

  @override
  void dispose() {
    _monitoringSubscription?.cancel();
    _pollTimer?.cancel();
    super.dispose();
  }

  Future<FullScanBundle> _loadBundle() async {
    final bundle = await widget.loader();
    await _restorePersistedSession(bundle);
    return bundle;
  }

  Future<void> _restorePersistedSession(FullScanBundle bundle) async {
    if (_activeSession != null) {
      return;
    }

    for (final test in bundle.guidedTests) {
      final restored = await widget.onRestoreTest(test.id);
      if (!mounted) {
        return;
      }
      if (restored.status != 'missing' && restored.testId.isNotEmpty) {
        setState(() {
          _activeSession = restored;
        });
        if (!restored.completed && !restored.failed) {
          _restartPolling();
        }
        return;
      }
    }
  }

  Future<void> _reload() async {
    setState(() {
      _future = _loadBundle();
      _reportMessage = null;
    });
  }

  Future<void> _exportJson(QuickScanReport report) async {
    final file = await _reportService.exportJsonReport(report);
    if (!mounted) {
      return;
    }
    setState(() {
      _reportMessage = 'JSON report exported to ${file.path}';
    });
  }

  Future<void> _exportText(QuickScanReport report) async {
    final file = await _reportService.exportTextReport(report);
    if (!mounted) {
      return;
    }
    setState(() {
      _reportMessage = 'Text report exported to ${file.path}';
    });
  }

  Future<void> _startGuidedTest(String testId) async {
    final session = await widget.onStartTest(testId);
    if (!mounted) {
      return;
    }
    setState(() {
      _activeSession = session;
    });
    _restartPolling();
  }

  Future<void> _pollActiveSession() async {
    final session = _activeSession;
    if (session == null || session.testId.isEmpty) {
      return;
    }

    final updated = await widget.onPollTest(session.testId);
    if (!mounted) {
      return;
    }
    setState(() {
      _activeSession = updated;
    });

    if (updated.completed || updated.failed) {
      _pollTimer?.cancel();
      _pollTimer = null;
    }
  }

  Future<void> _submitSessionEvent(String eventName) async {
    final session = _activeSession;
    if (session == null || session.testId.isEmpty) {
      return;
    }

    final updated = await widget.onSubmitTestEvent(session.testId, eventName);
    if (!mounted) {
      return;
    }
    setState(() {
      _activeSession = updated;
    });

    if (updated.completed || updated.failed) {
      _pollTimer?.cancel();
      _pollTimer = null;
    }
  }

  void _restartPolling() {
    _pollTimer?.cancel();
    _pollTimer = Timer.periodic(const Duration(seconds: 2), (_) {
      _pollActiveSession();
    });
  }

  @override
  Widget build(BuildContext context) {
    return DefaultTabController(
      length: 5,
      child: Scaffold(
        body: Container(
          decoration: const BoxDecoration(
            gradient: LinearGradient(
              colors: <Color>[
                Color(0xFFF3F6EF),
                Color(0xFFE2EBDE),
                Color(0xFFD0DDCD),
              ],
              begin: Alignment.topLeft,
              end: Alignment.bottomRight,
            ),
          ),
          child: SafeArea(
            child: FutureBuilder<FullScanBundle>(
              future: _future,
              builder: (context, snapshot) {
                if (snapshot.connectionState == ConnectionState.waiting &&
                    !snapshot.hasData) {
                  return const Center(child: CircularProgressIndicator());
                }

                if (snapshot.hasError && !snapshot.hasData) {
                  return Center(
                    child: Padding(
                      padding: const EdgeInsets.all(24),
                      child: Column(
                        mainAxisSize: MainAxisSize.min,
                        children: <Widget>[
                          const Text('Unable to load diagnostics from native providers.'),
                          const SizedBox(height: 12),
                          FilledButton.tonal(onPressed: _reload, child: const Text('Try again')),
                        ],
                      ),
                    ),
                  );
                }

                final bundle = snapshot.data ?? FullScanBundle.placeholder();
                final report = _liveReport ?? bundle.quickScan;

                return Column(
                  children: <Widget>[
                    Padding(
                      padding: const EdgeInsets.fromLTRB(24, 24, 24, 12),
                      child: Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: <Widget>[
                          Row(
                            children: <Widget>[
                              Expanded(
                                child: Text(
                                  'PC Health Diagnostics',
                                  style: Theme.of(context).textTheme.displaySmall?.copyWith(
                                        fontWeight: FontWeight.w700,
                                        color: const Color(0xFF16322E),
                                      ),
                                ),
                              ),
                              FilledButton.tonal(
                                onPressed: _reload,
                                child: const Text('Refresh'),
                              ),
                            ],
                          ),
                          const SizedBox(height: 10),
                          Text(
                            'Cross-platform desktop diagnostics with shared native core, guided tests, monitoring, fault rules, and exportable reports.',
                            style: Theme.of(context).textTheme.titleMedium?.copyWith(
                                  color: const Color(0xFF3E5F59),
                                ),
                          ),
                          const SizedBox(height: 20),
                          Wrap(
                            spacing: 16,
                            runSpacing: 16,
                            children: <Widget>[
                              StatCard(
                                label: 'Health Score',
                                value: '${report.score}',
                                detail: report.summary,
                                accent: const Color(0xFF0E7C66),
                              ),
                              StatCard(
                                label: 'Platform',
                                value: report.platform.toUpperCase(),
                                detail: report.generatedAt.isEmpty ? report.source : report.generatedAt,
                                accent: const Color(0xFF4D6CFA),
                              ),
                              StatCard(
                                label: 'Guided Tests',
                                value: '${bundle.guidedTests.length}',
                                detail: bundle.reports.formats.join(', '),
                                accent: const Color(0xFFB9602E),
                              ),
                              StatCard(
                                label: 'Monitoring',
                                value: '${report.monitoring.intervalSeconds}s',
                                detail: report.monitoring.watch.join(', '),
                                accent: const Color(0xFF7A8F20),
                              ),
                            ],
                          ),
                          if (_reportMessage != null) ...<Widget>[
                            const SizedBox(height: 12),
                            Text(
                              _reportMessage!,
                              style: Theme.of(context).textTheme.bodyMedium?.copyWith(
                                    color: const Color(0xFF234740),
                                  ),
                            ),
                          ],
                          const SizedBox(height: 12),
                          Text(
                            report.generatedAt.isEmpty
                                ? 'Live monitoring is waiting for the first sample.'
                                : 'Live monitoring active. Latest quick sample: ${report.generatedAt}',
                            style: Theme.of(context).textTheme.bodyMedium?.copyWith(
                                  color: const Color(0xFF325D55),
                                ),
                          ),
                        ],
                      ),
                    ),
                    const TabBar(
                      isScrollable: true,
                      tabs: <Tab>[
                        Tab(text: 'Overview'),
                        Tab(text: 'Hardware'),
                        Tab(text: 'Peripherals'),
                        Tab(text: 'Guided Tests'),
                        Tab(text: 'Logs & Reports'),
                      ],
                    ),
                    Expanded(
                      child: TabBarView(
                        children: <Widget>[
                          _OverviewTab(report: report),
                          _HardwareTab(report: report),
                          _PeripheralsTab(report: report),
                          _GuidedTestsTab(
                            bundle: bundle,
                            activeSession: _activeSession,
                            onStartTest: _startGuidedTest,
                            onPoll: _pollActiveSession,
                            onSubmitEvent: _submitSessionEvent,
                          ),
                          _LogsAndReportsTab(
                            bundle: bundle,
                            report: report,
                            onExportJson: () => _exportJson(report),
                            onExportText: () => _exportText(report),
                            onExportHtml: () => _reportService.exportHtmlReport(report),
                            monitoringHistory: widget.monitoringService.snapshotHistory(),
                          ),
                        ],
                      ),
                    ),
                  ],
                );
              },
            ),
          ),
        ),
      ),
    );
  }
}

class _OverviewTab extends StatelessWidget {
  const _OverviewTab({required this.report});

  final QuickScanReport report;

  @override
  Widget build(BuildContext context) {
    return ListView(
      padding: const EdgeInsets.all(24),
      children: <Widget>[
        SectionPanel(
          title: 'Priority Issues',
          child: report.issues.isEmpty
              ? const Text('No immediate issues were flagged by the current ruleset.')
              : Column(
                  crossAxisAlignment: CrossAxisAlignment.start,
                  children: report.issues
                      .map(
                        (issue) => Padding(
                          padding: const EdgeInsets.only(bottom: 8),
                          child: Text('- $issue'),
                        ),
                      )
                      .toList(growable: false),
                ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Monitoring Policy',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              _kv('Interval', '${report.monitoring.intervalSeconds} seconds'),
              _kv(
                'Throttle on battery saver',
                report.monitoring.throttleOnBatterySaver ? 'Yes' : 'No',
              ),
              _kv('Watch list', report.monitoring.watch.join(', ')),
            ],
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Pipeline Events',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: report.events.isEmpty
                ? const <Widget>[Text('No engine events emitted yet.')]
                : report.events
                    .map(
                      (event) => Padding(
                        padding: const EdgeInsets.only(bottom: 8),
                        child: Text('${event.category.toUpperCase()}: ${event.message}'),
                      ),
                    )
                    .toList(growable: false),
          ),
        ),
      ],
    );
  }
}

class _HardwareTab extends StatelessWidget {
  const _HardwareTab({required this.report});

  final QuickScanReport report;

  @override
  Widget build(BuildContext context) {
    return ListView(
      padding: const EdgeInsets.all(24),
      children: <Widget>[
        SectionPanel(
          title: 'Battery',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              _kv('Status', report.battery.status),
              _kv('Charge', _valueOrUnavailable(report.battery.chargePercent, '%')),
              _kv('Health', _valueOrUnavailable(report.battery.healthPercent, '%')),
              _kv('Charging', report.battery.charging ? 'Yes' : 'No'),
            ],
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'CPU / GPU / Memory',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              _kv('CPU cores', '${report.cpu.logicalCores}'),
              _kv('CPU architecture', report.cpu.architecture),
              _kv('GPU', report.gpu.name),
              _kv('GPU driver', report.gpu.driverVersion),
              _kv('GPU utilization', _valueOrUnavailable(report.gpu.utilizationPercent, '%')),
              _kv('GPU temperature', _valueOrUnavailable(report.gpu.temperatureCelsius, ' C')),
              _kv('Memory total', '${report.memory.totalMb} MB'),
              _kv('Memory available', '${report.memory.availableMb} MB'),
              _kv('Memory notes', report.memory.notes),
            ],
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Storage & Thermals',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              ...report.storage.map(
                (device) => Padding(
                  padding: const EdgeInsets.only(bottom: 10),
                  child: Text(
                    '${device.name} (${device.type})  free ${device.freeSpaceGb ?? '-'} GB / ${device.totalSpaceGb ?? '-'} GB  health ${device.healthPercent ?? '-'}%',
                  ),
                ),
              ),
              if (report.storage.isEmpty) const Text('No storage devices reported.'),
              const SizedBox(height: 8),
              _kv('CPU temp', _valueOrUnavailable(report.thermal.cpuTempCelsius, ' C')),
              _kv('GPU temp', _valueOrUnavailable(report.thermal.gpuTempCelsius, ' C')),
              _kv('Fan RPM', _valueOrUnavailable(report.thermal.fanRpm, '')),
              _kv('Thermal notes', report.thermal.notes),
            ],
          ),
        ),
      ],
    );
  }
}

class _PeripheralsTab extends StatelessWidget {
  const _PeripheralsTab({required this.report});

  final QuickScanReport report;

  @override
  Widget build(BuildContext context) {
    return ListView(
      padding: const EdgeInsets.all(24),
      children: <Widget>[
        SectionPanel(
          title: 'Network & Audio',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              ...report.network.map(
                (adapter) => Padding(
                  padding: const EdgeInsets.only(bottom: 8),
                  child: Text('${adapter.name} (${adapter.type})  connected: ${adapter.connected ? 'Yes' : 'No'}'),
                ),
              ),
              if (report.network.isEmpty) const Text('No network adapters reported.'),
              const SizedBox(height: 12),
              ...report.audio.map(
                (device) => Padding(
                  padding: const EdgeInsets.only(bottom: 8),
                  child: Text('${device.name} (${device.direction})  default: ${device.defaultDevice ? 'Yes' : 'No'}'),
                ),
              ),
              if (report.audio.isEmpty) const Text('No audio devices reported.'),
            ],
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Display / Camera / Input',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              ...report.displays.map(
                (display) => Padding(
                  padding: const EdgeInsets.only(bottom: 8),
                  child: Text(
                    '${display.name}  ${display.resolution}  ${display.refreshHz ?? '-'} Hz  primary: ${display.primary ? 'Yes' : 'No'}',
                  ),
                ),
              ),
              if (report.displays.isEmpty) const Text('No displays reported.'),
              const SizedBox(height: 12),
              ...report.cameras.map(
                (camera) => Padding(
                  padding: const EdgeInsets.only(bottom: 8),
                  child: Text('${camera.name}  accessible: ${camera.accessible ? 'Yes' : 'No'}  ${camera.notes}'),
                ),
              ),
              if (report.cameras.isEmpty) const Text('No cameras reported.'),
              const SizedBox(height: 12),
              ...report.input.map(
                (device) => Padding(
                  padding: const EdgeInsets.only(bottom: 8),
                  child: Text('${device.name} (${device.type})  available: ${device.available ? 'Yes' : 'No'}'),
                ),
              ),
              if (report.input.isEmpty) const Text('No input devices reported.'),
            ],
          ),
        ),
      ],
    );
  }
}

class _GuidedTestsTab extends StatelessWidget {
  const _GuidedTestsTab({
    required this.bundle,
    required this.activeSession,
    required this.onStartTest,
    required this.onPoll,
    required this.onSubmitEvent,
  });

  final FullScanBundle bundle;
  final StartedTestSession? activeSession;
  final Future<void> Function(String testId) onStartTest;
  final Future<void> Function() onPoll;
  final Future<void> Function(String eventName) onSubmitEvent;

  @override
  Widget build(BuildContext context) {
    return ListView(
      padding: const EdgeInsets.all(24),
      children: <Widget>[
        if (activeSession != null) ...<Widget>[
          SectionPanel(
            title: 'Active Session',
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: <Widget>[
                _kv('Test', activeSession!.testId),
                _kv('State path', activeSession!.statePath),
                _kv('Status', activeSession!.status),
                _kv('Next instruction', activeSession!.nextInstruction),
                _kv('Cancelable', activeSession!.canCancel ? 'Yes' : 'No'),
                _kv(
                  'Persist partial results',
                  activeSession!.persistPartialResults ? 'Yes' : 'No',
                ),
                _kv('Completed', activeSession!.completed ? 'Yes' : 'No'),
                _kv('Failed', activeSession!.failed ? 'Yes' : 'No'),
                const SizedBox(height: 8),
                Wrap(
                  spacing: 12,
                  runSpacing: 12,
                  children: <Widget>[
                    FilledButton.tonal(onPressed: onPoll, child: const Text('Poll State')),
                    FilledButton.tonal(
                      onPressed: activeSession!.completed || activeSession!.failed
                          ? null
                          : () => onSubmitEvent('next'),
                      child: const Text('Next'),
                    ),
                    FilledButton.tonal(
                      onPressed: activeSession!.completed || activeSession!.failed
                          ? null
                          : () => onSubmitEvent('fail'),
                      child: const Text('Fail'),
                    ),
                    FilledButton.tonal(
                      onPressed: activeSession!.canCancel &&
                              !activeSession!.completed &&
                              !activeSession!.failed
                          ? () => onSubmitEvent('cancel')
                          : null,
                      child: const Text('Cancel'),
                    ),
                  ],
                ),
                if (activeSession!.history.isNotEmpty) ...<Widget>[
                  const SizedBox(height: 12),
                  ...activeSession!.history.map(
                    (entry) => Padding(
                      padding: const EdgeInsets.only(bottom: 6),
                      child: Text('- $entry'),
                    ),
                  ),
                ],
              ],
            ),
          ),
          const SizedBox(height: 16),
        ],
        SectionPanel(
          title: 'Guided Test Catalog',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: bundle.guidedTests.isEmpty
                ? const <Widget>[Text('No guided tests are currently available.')]
                : bundle.guidedTests
                    .map(
                      (test) => Padding(
                        padding: const EdgeInsets.only(bottom: 20),
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: <Widget>[
                            Row(
                              children: <Widget>[
                                Expanded(
                                  child: Text(
                                    '${test.title} (${test.category})',
                                    style: Theme.of(context).textTheme.titleMedium?.copyWith(
                                          fontWeight: FontWeight.w700,
                                        ),
                                  ),
                                ),
                                FilledButton.tonal(
                                  onPressed: () => onStartTest(test.id),
                                  child: const Text('Start'),
                                ),
                              ],
                            ),
                            const SizedBox(height: 8),
                            ...test.steps.map(
                              (step) => Padding(
                                padding: const EdgeInsets.only(bottom: 6),
                                child: Text('${step.title}: ${step.instruction}'),
                              ),
                            ),
                          ],
                        ),
                      ),
                    )
                    .toList(growable: false),
          ),
        ),
      ],
    );
  }
}

class _LogsAndReportsTab extends StatelessWidget {
  const _LogsAndReportsTab({
    required this.bundle,
    required this.report,
    required this.onExportJson,
    required this.onExportText,
    required this.onExportHtml,
    required this.monitoringHistory,
  });

  final FullScanBundle bundle;
  final QuickScanReport report;
  final Future<void> Function() onExportJson;
  final Future<void> Function() onExportText;
  final Future<File> Function() onExportHtml;
  final List<QuickScanReport> monitoringHistory;

  @override
  Widget build(BuildContext context) {
    return ListView(
      padding: const EdgeInsets.all(24),
      children: <Widget>[
        SectionPanel(
          title: 'Report Settings',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: <Widget>[
              _kv('Formats', bundle.reports.formats.join(', ')),
              _kv('Retention', bundle.reports.retention),
              _kv(
                'Telemetry default',
                bundle.reports.security.telemetryDefault ? 'Enabled' : 'Disabled',
              ),
              _kv(
                'Basic scans require admin',
                bundle.reports.security.basicScansRequireAdmin ? 'Yes' : 'No',
              ),
              _kv(
                'Advanced tests require elevation',
                bundle.reports.security.advancedTestsRequireElevation ? 'Yes' : 'No',
              ),
              const SizedBox(height: 8),
              Wrap(
                spacing: 12,
                runSpacing: 12,
                children: <Widget>[
                  FilledButton(onPressed: onExportJson, child: const Text('Export JSON')),
                  FilledButton.tonal(onPressed: onExportText, child: const Text('Export Text')),
                  FilledButton.tonal(
                    onPressed: () => onExportHtml(),
                    child: const Text('Export HTML'),
                  ),
                ],
              ),
            ],
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Driver Findings',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: report.drivers.issues.isEmpty
                ? const <Widget>[Text('No driver issues flagged by the current provider.')]
                : report.drivers.issues
                    .map(
                      (issue) => Padding(
                        padding: const EdgeInsets.only(bottom: 8),
                        child: Text('${issue.severity.toUpperCase()}  ${issue.device}: ${issue.message}'),
                      ),
                    )
                    .toList(growable: false),
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Diagnostic Logs',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: report.logs.isEmpty
                ? const <Widget>[Text('No log entries were returned by the native core.')]
                : report.logs
                    .map(
                      (log) => Padding(
                        padding: const EdgeInsets.only(bottom: 8),
                        child: Text(
                          '[${log.severity}] ${log.module}  ${log.message}  (${log.rawSource})',
                        ),
                      ),
                    )
                    .toList(growable: false),
          ),
        ),
        const SizedBox(height: 16),
        SectionPanel(
          title: 'Monitoring History',
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: monitoringHistory.isEmpty
                ? const <Widget>[Text('No monitoring samples have been collected yet.')]
                : monitoringHistory
                    .map(
                      (sample) => Padding(
                        padding: const EdgeInsets.only(bottom: 8),
                        child: Text(
                          '${sample.generatedAt}  score ${sample.score}  battery ${sample.battery.chargePercent ?? '-'}%',
                        ),
                      ),
                    )
                    .toList(growable: false),
          ),
        ),
      ],
    );
  }
}

Widget _kv(String label, String value) {
  return Padding(
    padding: const EdgeInsets.only(bottom: 10),
    child: RichText(
      text: TextSpan(
        style: const TextStyle(color: Color(0xFF213834), height: 1.45),
        children: <TextSpan>[
          TextSpan(
            text: '$label: ',
            style: const TextStyle(fontWeight: FontWeight.w700),
          ),
          TextSpan(text: value),
        ],
      ),
    ),
  );
}

String _valueOrUnavailable(int? value, String suffix) {
  if (value == null) {
    return 'Unavailable';
  }
  return '$value$suffix';
}
