#include "platform/windows/windows_camera_provider.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfobjects.h>
#include <mfreadwrite.h>
#include <wrl/client.h>

#include <string>
#include "platform/windows/windows_utils.hpp"

namespace phd {

std::vector<CameraInfo> WindowsCameraProvider::ReadAll() {
  std::vector<CameraInfo> cameras;
  HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  const bool com_initialized = SUCCEEDED(init);

  if (FAILED(MFStartup(MF_VERSION))) {
    if (com_initialized) {
      CoUninitialize();
    }
    return cameras;
  }

  Microsoft::WRL::ComPtr<IMFAttributes> attributes;
  if (SUCCEEDED(MFCreateAttributes(attributes.GetAddressOf(), 1)) &&
      SUCCEEDED(attributes->SetGUID(
          MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE,
          MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID))) {
    IMFActivate** devices = nullptr;
    UINT32 count = 0;
    if (SUCCEEDED(MFEnumDeviceSources(attributes.Get(), &devices, &count))) {
      for (UINT32 index = 0; index < count; ++index) {
        WCHAR* friendly_name = nullptr;
        UINT32 name_length = 0;
        std::string name = "Camera";
        if (SUCCEEDED(devices[index]->GetAllocatedString(
                MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME,
                &friendly_name,
                &name_length)) &&
            friendly_name != nullptr) {
          name = Narrow(friendly_name);
          CoTaskMemFree(friendly_name);
        }

        Microsoft::WRL::ComPtr<IMFMediaSource> media_source;
        const bool accessible = SUCCEEDED(devices[index]->ActivateObject(
            __uuidof(IMFMediaSource), reinterpret_cast<void**>(media_source.GetAddressOf())));
        if (media_source != nullptr) {
          media_source->Shutdown();
        }

        cameras.push_back(
            {name,
             accessible,
             accessible ? "Enumerated and activated via Media Foundation"
                        : "Enumerated but activation failed via Media Foundation"});
        devices[index]->Release();
      }
      CoTaskMemFree(devices);
    }
  }

  MFShutdown();
  if (com_initialized) {
    CoUninitialize();
  }

  return cameras;
}

}  // namespace phd
