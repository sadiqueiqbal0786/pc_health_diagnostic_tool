import 'dart:ffi';
import 'dart:io';

import 'package:ffi/ffi.dart';

typedef _GetQuickScanNative = Pointer<Utf8> Function();
typedef _GetQuickScanDart = Pointer<Utf8> Function();
typedef _StartTestNative = Pointer<Utf8> Function(Pointer<Utf8>);
typedef _StartTestDart = Pointer<Utf8> Function(Pointer<Utf8>);
typedef _SubmitTestEventNative = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>);
typedef _SubmitTestEventDart = Pointer<Utf8> Function(Pointer<Utf8>, Pointer<Utf8>);
typedef _FreeStringNative = Void Function(Pointer<Utf8>);
typedef _FreeStringDart = void Function(Pointer<Utf8>);

class NativeBindings {
  NativeBindings._(this._library)
      : _getQuickScan = _library.lookupFunction<_GetQuickScanNative, _GetQuickScanDart>(
          'phd_get_quick_scan_json',
        ),
        _runFullScan = _library.lookupFunction<_GetQuickScanNative, _GetQuickScanDart>(
          'phd_run_full_scan_json',
        ),
        _getGuidedTests = _library.lookupFunction<_GetQuickScanNative, _GetQuickScanDart>(
          'phd_get_guided_test_catalog_json',
        ),
        _startTest = _library.lookupFunction<_StartTestNative, _StartTestDart>(
          'phd_start_test_json',
        ),
        _pollTest = _library.lookupFunction<_StartTestNative, _StartTestDart>(
          'phd_poll_test_json',
        ),
        _restoreTest = _library.lookupFunction<_StartTestNative, _StartTestDart>(
          'phd_restore_test_json',
        ),
        _submitTestEvent =
            _library.lookupFunction<_SubmitTestEventNative, _SubmitTestEventDart>(
          'phd_submit_test_event_json',
        ),
        _freeString = _library.lookupFunction<_FreeStringNative, _FreeStringDart>(
          'phd_free_string',
        );

  final DynamicLibrary _library;
  final _GetQuickScanDart _getQuickScan;
  final _GetQuickScanDart _runFullScan;
  final _GetQuickScanDart _getGuidedTests;
  final _StartTestDart _startTest;
  final _StartTestDart _pollTest;
  final _StartTestDart _restoreTest;
  final _SubmitTestEventDart _submitTestEvent;
  final _FreeStringDart _freeString;

  static NativeBindings load() {
    return NativeBindings._(_openLibrary());
  }

  String getQuickScanJson() {
    return _readString(_getQuickScan());
  }

  String runFullScanJson() {
    return _readString(_runFullScan());
  }

  String getGuidedTestCatalogJson() {
    return _readString(_getGuidedTests());
  }

  String startTestJson(String testId) {
    final pointer = testId.toNativeUtf8();
    try {
      return _readString(_startTest(pointer));
    } finally {
      calloc.free(pointer);
    }
  }

  String pollTestJson(String testId) {
    final pointer = testId.toNativeUtf8();
    try {
      return _readString(_pollTest(pointer));
    } finally {
      calloc.free(pointer);
    }
  }

  String restoreTestJson(String testId) {
    final pointer = testId.toNativeUtf8();
    try {
      return _readString(_restoreTest(pointer));
    } finally {
      calloc.free(pointer);
    }
  }

  String submitTestEventJson(String testId, String eventName) {
    final testPointer = testId.toNativeUtf8();
    final eventPointer = eventName.toNativeUtf8();
    try {
      return _readString(_submitTestEvent(testPointer, eventPointer));
    } finally {
      calloc.free(testPointer);
      calloc.free(eventPointer);
    }
  }

  String _readString(Pointer<Utf8> pointer) {
    if (pointer == nullptr) {
      return '{}';
    }

    try {
      return pointer.toDartString();
    } finally {
      _freeString(pointer);
    }
  }

  static DynamicLibrary _openLibrary() {
    if (Platform.isWindows) {
      return DynamicLibrary.open('pc_health_native.dll');
    }
    if (Platform.isLinux) {
      try {
        return DynamicLibrary.open('libpc_health_native.so');
      } on ArgumentError {
        return DynamicLibrary.open('lib/libpc_health_native.so');
      }
    }
    throw UnsupportedError('Diagnostics are only supported on Windows and Linux.');
  }
}
