import 'package:flutter/material.dart';
import 'package:pc_health_diagnostic_tool/models/diagnostic_models.dart';

import 'screens/dashboard_screen.dart';
import 'services/diagnostic_service.dart';
import 'services/monitoring_service.dart';

void main() {
  WidgetsFlutterBinding.ensureInitialized();
  runApp(const PcHealthDiagnosticApp());
}

class PcHealthDiagnosticApp extends StatefulWidget {
  const PcHealthDiagnosticApp({super.key});

  @override
  State<PcHealthDiagnosticApp> createState() => _PcHealthDiagnosticAppState();
}

class _PcHealthDiagnosticAppState extends State<PcHealthDiagnosticApp> {
  late final DiagnosticService _service;
  late final MonitoringService _monitoringService;
  late final Stream<QuickScanReport> _monitoringStream;

  @override
  void initState() {
    super.initState();
    _service = DiagnosticService();
    _monitoringService = MonitoringService(_service);
    _monitoringStream = _monitoringService.start();
  }

  @override
  void dispose() {
    _monitoringService.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'PC Health Diagnostics',
      debugShowCheckedModeBanner: false,
      theme: ThemeData(
        colorScheme: ColorScheme.fromSeed(
          seedColor: const Color(0xFF0E7C66),
          brightness: Brightness.light,
        ),
        scaffoldBackgroundColor: const Color(0xFFF4F7F1),
        useMaterial3: true,
        fontFamily: 'Georgia',
      ),
      home: DashboardScreen(
        loader: () => _service.loadFullScan(),
        monitoringStream: _monitoringStream,
        monitoringService: _monitoringService,
        onStartTest: _service.startTest,
        onPollTest: _service.pollTest,
        onRestoreTest: _service.restoreTest,
        onSubmitTestEvent: _service.submitTestEvent,
      ),
    );
  }
}
