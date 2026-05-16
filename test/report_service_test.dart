import 'dart:io';

import 'package:flutter_test/flutter_test.dart';
import 'package:pc_health_diagnostic_tool/models/diagnostic_models.dart';
import 'package:pc_health_diagnostic_tool/services/report_service.dart';

void main() {
  test('ReportService exports HTML report', () async {
    final service = ReportService();
    final file = await service.exportHtmlReport(QuickScanReport.placeholder());

    expect(await file.exists(), isTrue);
    expect(await file.readAsString(), contains('PC Health Diagnostics'));

    final directory = Directory(
      '${Directory.current.path}${Platform.pathSeparator}reports',
    );
    if (await directory.exists()) {
      await directory.delete(recursive: true);
    }
  });
}
