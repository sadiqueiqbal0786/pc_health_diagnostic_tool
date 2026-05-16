import 'dart:convert';

class QuickScanReport {
  const QuickScanReport({
    required this.generatedAt,
    required this.platform,
    required this.score,
    required this.battery,
    required this.cpu,
    required this.gpu,
    required this.memory,
    required this.storage,
    required this.thermal,
    required this.network,
    required this.audio,
    required this.displays,
    required this.cameras,
    required this.input,
    required this.monitoring,
    required this.drivers,
    required this.issues,
    required this.events,
    required this.logs,
    required this.summary,
    required this.source,
  });

  factory QuickScanReport.fromJson(String rawJson) {
    final data = jsonDecode(rawJson) as Map<String, dynamic>;
    return QuickScanReport(
      generatedAt: data['generatedAt'] as String? ?? '',
      platform: data['platform'] as String? ?? 'unknown',
      score: (data['score'] as num?)?.toInt() ?? 0,
      battery: BatterySnapshot.fromMap(data['battery'] as Map<String, dynamic>?),
      cpu: CpuSnapshot.fromMap(data['cpu'] as Map<String, dynamic>?),
      gpu: GpuSnapshot.fromMap(data['gpu'] as Map<String, dynamic>?),
      memory: MemorySnapshot.fromMap(data['memory'] as Map<String, dynamic>?),
      storage: ((data['storage'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => StorageSnapshot.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      thermal: ThermalSnapshot.fromMap(data['thermal'] as Map<String, dynamic>?),
      network: ((data['network'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => NetworkAdapterSnapshot.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      audio: ((data['audio'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => AudioDeviceSnapshot.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      displays: ((data['displays'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => DisplaySnapshot.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      cameras: ((data['cameras'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => CameraSnapshot.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      input: ((data['input'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => InputDeviceSnapshot.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      monitoring: MonitoringConfig.fromMap(data['monitoring'] as Map<String, dynamic>?),
      drivers: DriverSnapshot.fromMap(data['drivers'] as Map<String, dynamic>?),
      issues: ((data['issues'] as List<dynamic>?) ?? const <dynamic>[])
          .map((issue) => issue.toString())
          .toList(growable: false),
      events: ((data['events'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => DiagnosticEvent.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      logs: ((data['logs'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => LogEntry.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      summary: data['summary'] as String? ?? 'No summary available.',
      source: data['source'] as String? ?? 'native',
    );
  }

  factory QuickScanReport.placeholder() {
    return QuickScanReport(
      generatedAt: '',
      platform: 'unknown',
      score: 0,
      battery: const BatterySnapshot.unavailable(),
      cpu: const CpuSnapshot.unavailable(),
      gpu: const GpuSnapshot.empty(),
      memory: const MemorySnapshot.empty(),
      storage: const <StorageSnapshot>[],
      thermal: const ThermalSnapshot.empty(),
      network: const <NetworkAdapterSnapshot>[],
      audio: const <AudioDeviceSnapshot>[],
      displays: const <DisplaySnapshot>[],
      cameras: const <CameraSnapshot>[],
      input: const <InputDeviceSnapshot>[],
      monitoring: const MonitoringConfig.empty(),
      drivers: const DriverSnapshot.empty(),
      issues: const <String>[],
      events: const <DiagnosticEvent>[],
      logs: const <LogEntry>[],
      summary: 'Waiting for native diagnostics.',
      source: 'placeholder',
    );
  }

  final String generatedAt;
  final String platform;
  final int score;
  final BatterySnapshot battery;
  final CpuSnapshot cpu;
  final GpuSnapshot gpu;
  final MemorySnapshot memory;
  final List<StorageSnapshot> storage;
  final ThermalSnapshot thermal;
  final List<NetworkAdapterSnapshot> network;
  final List<AudioDeviceSnapshot> audio;
  final List<DisplaySnapshot> displays;
  final List<CameraSnapshot> cameras;
  final List<InputDeviceSnapshot> input;
  final MonitoringConfig monitoring;
  final DriverSnapshot drivers;
  final List<String> issues;
  final List<DiagnosticEvent> events;
  final List<LogEntry> logs;
  final String summary;
  final String source;

  Map<String, dynamic> toMap() {
    return <String, dynamic>{
      'generatedAt': generatedAt,
      'platform': platform,
      'score': score,
      'battery': battery.toMap(),
      'cpu': cpu.toMap(),
      'gpu': gpu.toMap(),
      'memory': memory.toMap(),
      'storage': storage.map((e) => e.toMap()).toList(growable: false),
      'thermal': thermal.toMap(),
      'network': network.map((e) => e.toMap()).toList(growable: false),
      'audio': audio.map((e) => e.toMap()).toList(growable: false),
      'displays': displays.map((e) => e.toMap()).toList(growable: false),
      'cameras': cameras.map((e) => e.toMap()).toList(growable: false),
      'input': input.map((e) => e.toMap()).toList(growable: false),
      'monitoring': monitoring.toMap(),
      'drivers': drivers.toMap(),
      'issues': issues,
      'events': events.map((e) => e.toMap()).toList(growable: false),
      'logs': logs.map((e) => e.toMap()).toList(growable: false),
      'summary': summary,
      'source': source,
    };
  }
}

class FullScanBundle {
  const FullScanBundle({
    required this.quickScan,
    required this.guidedTests,
    required this.reports,
  });

  factory FullScanBundle.fromJson(String rawJson) {
    final data = jsonDecode(rawJson) as Map<String, dynamic>;
    return FullScanBundle(
      quickScan: QuickScanReport.fromJson(jsonEncode(data['quickScan'] ?? const <String, dynamic>{})),
      guidedTests: ((data['guidedTests'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => GuidedTestDefinition.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
      reports: ReportConfig.fromMap(data['reports'] as Map<String, dynamic>?),
    );
  }

  factory FullScanBundle.placeholder() {
    return FullScanBundle(
      quickScan: QuickScanReport.placeholder(),
      guidedTests: const <GuidedTestDefinition>[],
      reports: const ReportConfig.empty(),
    );
  }

  final QuickScanReport quickScan;
  final List<GuidedTestDefinition> guidedTests;
  final ReportConfig reports;
}

class ReportConfig {
  const ReportConfig({
    required this.formats,
    required this.retention,
    required this.security,
  });

  const ReportConfig.empty()
      : formats = const <String>[],
        retention = 'session-only',
        security = const SecurityConfig.empty();

  factory ReportConfig.fromMap(Map<String, dynamic>? data) {
    return ReportConfig(
      formats: ((data?['formats'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => entry.toString())
          .toList(growable: false),
      retention: data?['retention'] as String? ?? 'session-only',
      security: SecurityConfig.fromMap(data?['security'] as Map<String, dynamic>?),
    );
  }

  final List<String> formats;
  final String retention;
  final SecurityConfig security;
}

class SecurityConfig {
  const SecurityConfig({
    required this.telemetryDefault,
    required this.basicScansRequireAdmin,
    required this.advancedTestsRequireElevation,
  });

  const SecurityConfig.empty()
      : telemetryDefault = false,
        basicScansRequireAdmin = false,
        advancedTestsRequireElevation = true;

  factory SecurityConfig.fromMap(Map<String, dynamic>? data) {
    return SecurityConfig(
      telemetryDefault: data?['telemetryDefault'] as bool? ?? false,
      basicScansRequireAdmin: data?['basicScansRequireAdmin'] as bool? ?? false,
      advancedTestsRequireElevation: data?['advancedTestsRequireElevation'] as bool? ?? true,
    );
  }

  final bool telemetryDefault;
  final bool basicScansRequireAdmin;
  final bool advancedTestsRequireElevation;
}

class GuidedTestDefinition {
  const GuidedTestDefinition({
    required this.id,
    required this.title,
    required this.category,
    required this.steps,
  });

  factory GuidedTestDefinition.fromMap(Map<String, dynamic> data) {
    return GuidedTestDefinition(
      id: data['id'] as String? ?? '',
      title: data['title'] as String? ?? '',
      category: data['category'] as String? ?? '',
      steps: ((data['steps'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => GuidedTestStep.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
    );
  }

  final String id;
  final String title;
  final String category;
  final List<GuidedTestStep> steps;
}

class GuidedTestStep {
  const GuidedTestStep({
    required this.id,
    required this.title,
    required this.instruction,
  });

  factory GuidedTestStep.fromMap(Map<String, dynamic> data) {
    return GuidedTestStep(
      id: data['id'] as String? ?? '',
      title: data['title'] as String? ?? '',
      instruction: data['instruction'] as String? ?? '',
    );
  }

  final String id;
  final String title;
  final String instruction;
}

class StartedTestSession {
  const StartedTestSession({
    required this.testId,
    required this.statePath,
    required this.status,
    required this.nextInstruction,
    required this.canCancel,
    required this.persistPartialResults,
    required this.completed,
    required this.failed,
    required this.history,
  });

  factory StartedTestSession.fromJson(String rawJson) {
    final data = jsonDecode(rawJson) as Map<String, dynamic>;
    return StartedTestSession(
      testId: data['testId'] as String? ?? '',
      statePath: data['statePath'] as String? ?? '',
      status: data['status'] as String? ?? 'unknown',
      nextInstruction: data['nextInstruction'] as String? ?? '',
      canCancel: data['canCancel'] as bool? ?? false,
      persistPartialResults: data['persistPartialResults'] as bool? ?? false,
      completed: data['completed'] as bool? ?? false,
      failed: data['failed'] as bool? ?? false,
      history: ((data['history'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => entry.toString())
          .toList(growable: false),
    );
  }

  final String testId;
  final String statePath;
  final String status;
  final String nextInstruction;
  final bool canCancel;
  final bool persistPartialResults;
  final bool completed;
  final bool failed;
  final List<String> history;
}

class BatterySnapshot {
  const BatterySnapshot({
    required this.available,
    required this.chargePercent,
    required this.healthPercent,
    required this.charging,
    required this.status,
    required this.sourcePath,
  });

  const BatterySnapshot.unavailable()
      : available = false,
        chargePercent = null,
        healthPercent = null,
        charging = false,
        status = 'Battery unavailable',
        sourcePath = '';

  factory BatterySnapshot.fromMap(Map<String, dynamic>? data) {
    return BatterySnapshot(
      available: data?['available'] as bool? ?? false,
      chargePercent: (data?['chargePercent'] as num?)?.toInt(),
      healthPercent: (data?['healthPercent'] as num?)?.toInt(),
      charging: data?['charging'] as bool? ?? false,
      status: data?['status'] as String? ?? 'Unknown',
      sourcePath: data?['sourcePath'] as String? ?? '',
    );
  }

  final bool available;
  final int? chargePercent;
  final int? healthPercent;
  final bool charging;
  final String status;
  final String sourcePath;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'available': available,
        'chargePercent': chargePercent,
        'healthPercent': healthPercent,
        'charging': charging,
        'status': status,
        'sourcePath': sourcePath,
      };
}

class CpuSnapshot {
  const CpuSnapshot({
    required this.logicalCores,
    required this.architecture,
    required this.provider,
    required this.notes,
  });

  const CpuSnapshot.unavailable()
      : logicalCores = 0,
        architecture = 'unknown',
        provider = 'native',
        notes = 'CPU data unavailable';

  factory CpuSnapshot.fromMap(Map<String, dynamic>? data) {
    return CpuSnapshot(
      logicalCores: (data?['logicalCores'] as num?)?.toInt() ?? 0,
      architecture: data?['architecture'] as String? ?? 'unknown',
      provider: data?['provider'] as String? ?? 'native',
      notes: data?['notes'] as String? ?? '',
    );
  }

  final int logicalCores;
  final String architecture;
  final String provider;
  final String notes;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'logicalCores': logicalCores,
        'architecture': architecture,
        'provider': provider,
        'notes': notes,
      };
}

class GpuSnapshot {
  const GpuSnapshot({
    required this.name,
    required this.vendor,
    required this.driverVersion,
    required this.utilizationPercent,
    required this.temperatureCelsius,
    required this.vramMb,
    required this.available,
  });

  const GpuSnapshot.empty()
      : name = 'Unknown GPU',
        vendor = 'unknown',
        driverVersion = 'unknown',
        utilizationPercent = null,
        temperatureCelsius = null,
        vramMb = null,
        available = false;

  factory GpuSnapshot.fromMap(Map<String, dynamic>? data) {
    return GpuSnapshot(
      name: data?['name'] as String? ?? 'Unknown GPU',
      vendor: data?['vendor'] as String? ?? 'unknown',
      driverVersion: data?['driverVersion'] as String? ?? 'unknown',
      utilizationPercent: (data?['utilizationPercent'] as num?)?.toInt(),
      temperatureCelsius: (data?['temperatureCelsius'] as num?)?.toInt(),
      vramMb: (data?['vramMb'] as num?)?.toInt(),
      available: data?['available'] as bool? ?? false,
    );
  }

  final String name;
  final String vendor;
  final String driverVersion;
  final int? utilizationPercent;
  final int? temperatureCelsius;
  final int? vramMb;
  final bool available;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'name': name,
        'vendor': vendor,
        'driverVersion': driverVersion,
        'utilizationPercent': utilizationPercent,
        'temperatureCelsius': temperatureCelsius,
        'vramMb': vramMb,
        'available': available,
      };
}

class MemorySnapshot {
  const MemorySnapshot({
    required this.totalMb,
    required this.availableMb,
    required this.slotsUsed,
    required this.speedMhz,
    required this.notes,
  });

  const MemorySnapshot.empty()
      : totalMb = 0,
        availableMb = 0,
        slotsUsed = null,
        speedMhz = null,
        notes = 'Memory scan pending';

  factory MemorySnapshot.fromMap(Map<String, dynamic>? data) {
    return MemorySnapshot(
      totalMb: (data?['totalMb'] as num?)?.toInt() ?? 0,
      availableMb: (data?['availableMb'] as num?)?.toInt() ?? 0,
      slotsUsed: (data?['slotsUsed'] as num?)?.toInt(),
      speedMhz: (data?['speedMhz'] as num?)?.toInt(),
      notes: data?['notes'] as String? ?? '',
    );
  }

  final int totalMb;
  final int availableMb;
  final int? slotsUsed;
  final int? speedMhz;
  final String notes;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'totalMb': totalMb,
        'availableMb': availableMb,
        'slotsUsed': slotsUsed,
        'speedMhz': speedMhz,
        'notes': notes,
      };
}

class StorageSnapshot {
  const StorageSnapshot({
    required this.id,
    required this.name,
    required this.type,
    required this.healthPercent,
    required this.temperatureCelsius,
    required this.freeSpaceGb,
    required this.totalSpaceGb,
  });

  factory StorageSnapshot.fromMap(Map<String, dynamic> data) {
    return StorageSnapshot(
      id: data['id'] as String? ?? '',
      name: data['name'] as String? ?? '',
      type: data['type'] as String? ?? '',
      healthPercent: (data['healthPercent'] as num?)?.toInt(),
      temperatureCelsius: (data['temperatureCelsius'] as num?)?.toInt(),
      freeSpaceGb: (data['freeSpaceGb'] as num?)?.toInt(),
      totalSpaceGb: (data['totalSpaceGb'] as num?)?.toInt(),
    );
  }

  final String id;
  final String name;
  final String type;
  final int? healthPercent;
  final int? temperatureCelsius;
  final int? freeSpaceGb;
  final int? totalSpaceGb;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'id': id,
        'name': name,
        'type': type,
        'healthPercent': healthPercent,
        'temperatureCelsius': temperatureCelsius,
        'freeSpaceGb': freeSpaceGb,
        'totalSpaceGb': totalSpaceGb,
      };
}

class ThermalSnapshot {
  const ThermalSnapshot({
    required this.cpuTempCelsius,
    required this.gpuTempCelsius,
    required this.fanRpm,
    required this.notes,
  });

  const ThermalSnapshot.empty()
      : cpuTempCelsius = null,
        gpuTempCelsius = null,
        fanRpm = null,
        notes = 'Thermal scan pending';

  factory ThermalSnapshot.fromMap(Map<String, dynamic>? data) {
    return ThermalSnapshot(
      cpuTempCelsius: (data?['cpuTempCelsius'] as num?)?.toInt(),
      gpuTempCelsius: (data?['gpuTempCelsius'] as num?)?.toInt(),
      fanRpm: (data?['fanRpm'] as num?)?.toInt(),
      notes: data?['notes'] as String? ?? '',
    );
  }

  final int? cpuTempCelsius;
  final int? gpuTempCelsius;
  final int? fanRpm;
  final String notes;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'cpuTempCelsius': cpuTempCelsius,
        'gpuTempCelsius': gpuTempCelsius,
        'fanRpm': fanRpm,
        'notes': notes,
      };
}

class NetworkAdapterSnapshot {
  const NetworkAdapterSnapshot({
    required this.name,
    required this.type,
    required this.connected,
    required this.notes,
  });

  factory NetworkAdapterSnapshot.fromMap(Map<String, dynamic> data) {
    return NetworkAdapterSnapshot(
      name: data['name'] as String? ?? '',
      type: data['type'] as String? ?? '',
      connected: data['connected'] as bool? ?? false,
      notes: data['notes'] as String? ?? '',
    );
  }

  final String name;
  final String type;
  final bool connected;
  final String notes;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'name': name,
        'type': type,
        'connected': connected,
        'notes': notes,
      };
}

class AudioDeviceSnapshot {
  const AudioDeviceSnapshot({
    required this.name,
    required this.direction,
    required this.defaultDevice,
    required this.notes,
  });

  factory AudioDeviceSnapshot.fromMap(Map<String, dynamic> data) {
    return AudioDeviceSnapshot(
      name: data['name'] as String? ?? '',
      direction: data['direction'] as String? ?? '',
      defaultDevice: data['defaultDevice'] as bool? ?? false,
      notes: data['notes'] as String? ?? '',
    );
  }

  final String name;
  final String direction;
  final bool defaultDevice;
  final String notes;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'name': name,
        'direction': direction,
        'defaultDevice': defaultDevice,
        'notes': notes,
      };
}

class DisplaySnapshot {
  const DisplaySnapshot({
    required this.name,
    required this.resolution,
    required this.refreshHz,
    required this.primary,
  });

  factory DisplaySnapshot.fromMap(Map<String, dynamic> data) {
    return DisplaySnapshot(
      name: data['name'] as String? ?? '',
      resolution: data['resolution'] as String? ?? '',
      refreshHz: (data['refreshHz'] as num?)?.toInt(),
      primary: data['primary'] as bool? ?? false,
    );
  }

  final String name;
  final String resolution;
  final int? refreshHz;
  final bool primary;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'name': name,
        'resolution': resolution,
        'refreshHz': refreshHz,
        'primary': primary,
      };
}

class CameraSnapshot {
  const CameraSnapshot({
    required this.name,
    required this.accessible,
    required this.notes,
  });

  factory CameraSnapshot.fromMap(Map<String, dynamic> data) {
    return CameraSnapshot(
      name: data['name'] as String? ?? '',
      accessible: data['accessible'] as bool? ?? false,
      notes: data['notes'] as String? ?? '',
    );
  }

  final String name;
  final bool accessible;
  final String notes;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'name': name,
        'accessible': accessible,
        'notes': notes,
      };
}

class InputDeviceSnapshot {
  const InputDeviceSnapshot({
    required this.name,
    required this.type,
    required this.available,
  });

  factory InputDeviceSnapshot.fromMap(Map<String, dynamic> data) {
    return InputDeviceSnapshot(
      name: data['name'] as String? ?? '',
      type: data['type'] as String? ?? '',
      available: data['available'] as bool? ?? false,
    );
  }

  final String name;
  final String type;
  final bool available;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'name': name,
        'type': type,
        'available': available,
      };
}

class MonitoringConfig {
  const MonitoringConfig({
    required this.intervalSeconds,
    required this.throttleOnBatterySaver,
    required this.watch,
    required this.maxSamples,
  });

  const MonitoringConfig.empty()
      : intervalSeconds = 5,
        throttleOnBatterySaver = true,
        watch = const <String>[],
        maxSamples = 24;

  factory MonitoringConfig.fromMap(Map<String, dynamic>? data) {
      return MonitoringConfig(
        intervalSeconds: (data?['intervalSeconds'] as num?)?.toInt() ?? 5,
        throttleOnBatterySaver: data?['throttleOnBatterySaver'] as bool? ?? true,
        watch: ((data?['watch'] as List<dynamic>?) ?? const <dynamic>[])
            .map((entry) => entry.toString())
            .toList(growable: false),
        maxSamples: (data?['maxSamples'] as num?)?.toInt() ?? 24,
      );
    }

  final int intervalSeconds;
  final bool throttleOnBatterySaver;
  final List<String> watch;
  final int maxSamples;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'intervalSeconds': intervalSeconds,
        'throttleOnBatterySaver': throttleOnBatterySaver,
        'watch': watch,
        'maxSamples': maxSamples,
      };
}

class DriverSnapshot {
  const DriverSnapshot({
    required this.healthy,
    required this.issues,
  });

  const DriverSnapshot.empty()
      : healthy = true,
        issues = const <DriverIssue>[];

  factory DriverSnapshot.fromMap(Map<String, dynamic>? data) {
    return DriverSnapshot(
      healthy: data?['healthy'] as bool? ?? true,
      issues: ((data?['issues'] as List<dynamic>?) ?? const <dynamic>[])
          .map((entry) => DriverIssue.fromMap(entry as Map<String, dynamic>))
          .toList(growable: false),
    );
  }

  final bool healthy;
  final List<DriverIssue> issues;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'healthy': healthy,
        'issues': issues.map((e) => e.toMap()).toList(growable: false),
      };
}

class DriverIssue {
  const DriverIssue({
    required this.device,
    required this.severity,
    required this.message,
  });

  factory DriverIssue.fromMap(Map<String, dynamic> data) {
    return DriverIssue(
      device: data['device'] as String? ?? '',
      severity: data['severity'] as String? ?? '',
      message: data['message'] as String? ?? '',
    );
  }

  final String device;
  final String severity;
  final String message;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'device': device,
        'severity': severity,
        'message': message,
      };
}

class DiagnosticEvent {
  const DiagnosticEvent({
    required this.category,
    required this.message,
  });

  factory DiagnosticEvent.fromMap(Map<String, dynamic> data) {
    return DiagnosticEvent(
      category: data['category'] as String? ?? '',
      message: data['message'] as String? ?? '',
    );
  }

  final String category;
  final String message;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'category': category,
        'message': message,
      };
}

class LogEntry {
  const LogEntry({
    required this.timestamp,
    required this.module,
    required this.severity,
    required this.message,
    required this.rawSource,
  });

  factory LogEntry.fromMap(Map<String, dynamic> data) {
    return LogEntry(
      timestamp: data['timestamp'] as String? ?? '',
      module: data['module'] as String? ?? '',
      severity: data['severity'] as String? ?? '',
      message: data['message'] as String? ?? '',
      rawSource: data['rawSource'] as String? ?? '',
    );
  }

  final String timestamp;
  final String module;
  final String severity;
  final String message;
  final String rawSource;

  Map<String, dynamic> toMap() => <String, dynamic>{
        'timestamp': timestamp,
        'module': module,
        'severity': severity,
        'message': message,
        'rawSource': rawSource,
      };
}
