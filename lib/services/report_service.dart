import 'dart:convert';
import 'dart:io';

import '../models/diagnostic_models.dart';

class ReportService {
  Future<File> exportJsonReport(QuickScanReport report) async {
    final directory = await _ensureReportDirectory();
    final file = File('${directory.path}${Platform.pathSeparator}scan_report.json');
    return file.writeAsString(
      const JsonEncoder.withIndent('  ').convert(report.toMap()),
    );
  }

  Future<File> exportTextReport(QuickScanReport report) async {
    final directory = await _ensureReportDirectory();
    final file = File('${directory.path}${Platform.pathSeparator}scan_report.txt');
    final buffer = StringBuffer()
      ..writeln('PC Health Diagnostics')
      ..writeln('Generated: ${report.generatedAt}')
      ..writeln('Platform: ${report.platform}')
      ..writeln('Score: ${report.score}')
      ..writeln('Summary: ${report.summary}')
      ..writeln('')
      ..writeln('Issues:')
      ..writeln(report.issues.isEmpty ? 'None' : report.issues.join('\n'))
      ..writeln('')
      ..writeln('Battery: ${report.battery.status}')
      ..writeln('CPU: ${report.cpu.logicalCores} cores / ${report.cpu.architecture}')
      ..writeln('GPU: ${report.gpu.name}')
      ..writeln('Memory: ${report.memory.availableMb} MB free of ${report.memory.totalMb} MB')
      ..writeln('Storage devices: ${report.storage.length}')
      ..writeln('Driver issues: ${report.drivers.issues.length}');
    return file.writeAsString(buffer.toString());
  }

  Future<File> exportHtmlReport(QuickScanReport report) async {
    final directory = await _ensureReportDirectory();
    final file = File('${directory.path}${Platform.pathSeparator}scan_report.html');
    final html = '''
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <title>PC Health Diagnostics Report</title>
  <style>
    body { font-family: Segoe UI, Arial, sans-serif; margin: 32px; background: #f4f7f1; color: #16322e; }
    .card { background: white; border-radius: 16px; padding: 20px; margin-bottom: 16px; }
    h1, h2 { margin-top: 0; }
  </style>
</head>
<body>
  <h1>PC Health Diagnostics</h1>
  <div class="card">
    <h2>Summary</h2>
    <p>Generated: ${report.generatedAt}</p>
    <p>Platform: ${report.platform}</p>
    <p>Score: ${report.score}</p>
    <p>${report.summary}</p>
  </div>
  <div class="card">
    <h2>Issues</h2>
    <ul>${report.issues.map((issue) => '<li>$issue</li>').join()}</ul>
  </div>
  <div class="card">
    <h2>Hardware</h2>
    <p>Battery: ${report.battery.status}</p>
    <p>CPU: ${report.cpu.logicalCores} cores / ${report.cpu.architecture}</p>
    <p>GPU: ${report.gpu.name}</p>
    <p>Memory: ${report.memory.availableMb} MB free of ${report.memory.totalMb} MB</p>
  </div>
</body>
</html>
''';
    return file.writeAsString(html);
  }

  Future<Directory> _ensureReportDirectory() async {
    final directory = Directory(
      '${Directory.current.path}${Platform.pathSeparator}reports',
    );
    if (!await directory.exists()) {
      await directory.create(recursive: true);
    }
    return directory;
  }
}
