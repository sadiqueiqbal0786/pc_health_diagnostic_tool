#include "platform/windows/windows_audio_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmdeviceapi.h>
#include <functiondiscoverykeys_devpkey.h>
#include <propvarutil.h>
#include <wrl/client.h>

#include "platform/windows/windows_utils.hpp"

namespace phd {

namespace {

std::string ReadFriendlyName(IMMDevice* device) {
  if (device == nullptr) {
    return {};
  }

  Microsoft::WRL::ComPtr<IPropertyStore> properties;
  if (FAILED(device->OpenPropertyStore(STGM_READ, properties.GetAddressOf()))) {
    return {};
  }

  PROPVARIANT value;
  PropVariantInit(&value);
  const HRESULT read_result = properties->GetValue(PKEY_Device_FriendlyName, &value);
  if (FAILED(read_result) || value.vt != VT_LPWSTR || value.pwszVal == nullptr) {
    PropVariantClear(&value);
    return {};
  }

  const std::string friendly_name = Narrow(std::wstring(value.pwszVal));
  PropVariantClear(&value);
  return friendly_name;
}

}  // namespace

std::vector<AudioDeviceInfo> WindowsAudioProvider::ReadAll() {
  std::vector<AudioDeviceInfo> devices;
  HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  const bool com_initialized = SUCCEEDED(init);

  Microsoft::WRL::ComPtr<IMMDeviceEnumerator> enumerator;
  if (FAILED(CoCreateInstance(
          __uuidof(MMDeviceEnumerator),
          nullptr,
          CLSCTX_ALL,
          IID_PPV_ARGS(enumerator.GetAddressOf())))) {
    if (com_initialized) {
      CoUninitialize();
    }
    return devices;
  }

  struct EndpointType {
    EDataFlow flow;
    const char* label;
    const char* friendly_prefix;
  };
  const EndpointType types[] = {
      {eRender, "output", "Audio Output "},
      {eCapture, "input", "Audio Input "},
  };

  for (const auto& endpoint_type : types) {
    Microsoft::WRL::ComPtr<IMMDeviceCollection> collection;
    if (FAILED(enumerator->EnumAudioEndpoints(
            endpoint_type.flow, DEVICE_STATE_ACTIVE, collection.GetAddressOf()))) {
      continue;
    }

    UINT count = 0;
    collection->GetCount(&count);

    Microsoft::WRL::ComPtr<IMMDevice> default_device;
    LPWSTR default_id = nullptr;
    if (SUCCEEDED(enumerator->GetDefaultAudioEndpoint(
            endpoint_type.flow, eConsole, default_device.GetAddressOf())) &&
        default_device != nullptr) {
      default_device->GetId(&default_id);
    }

    for (UINT index = 0; index < count; ++index) {
      Microsoft::WRL::ComPtr<IMMDevice> device;
      if (FAILED(collection->Item(index, device.GetAddressOf()))) {
        continue;
      }

      LPWSTR device_id = nullptr;
      if (FAILED(device->GetId(&device_id))) {
        continue;
      }

      std::string friendly_name = ReadFriendlyName(device.Get());
      if (friendly_name.empty()) {
        friendly_name = std::string(endpoint_type.friendly_prefix) + std::to_string(index + 1);
      }
      const std::string device_identifier = Narrow(device_id);
      if (!device_identifier.empty()) {
        friendly_name += " [" + device_identifier + "]";
      }

      bool is_default = false;
      if (default_id != nullptr) {
        is_default = wcscmp(default_id, device_id) == 0;
      }

      devices.push_back({friendly_name, endpoint_type.label, is_default, "Enumerated via WASAPI"});
      CoTaskMemFree(device_id);
    }

    if (default_id != nullptr) {
      CoTaskMemFree(default_id);
    }
  }

  if (com_initialized) {
    CoUninitialize();
  }
  return devices;
}

}  // namespace phd
