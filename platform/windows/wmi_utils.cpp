#include "platform/windows/wmi_utils.hpp"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <OleAuto.h>
#include <Wbemidl.h>
#include <comdef.h>
#include <wrl/client.h>

#include <stdexcept>
#include <utility>

#include "platform/windows/windows_utils.hpp"

#pragma comment(lib, "wbemuuid.lib")

namespace {

class ScopedComInitializer {
 public:
  ScopedComInitializer() {
    const HRESULT init_result = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    initialized_ = SUCCEEDED(init_result);
    if (SUCCEEDED(init_result) || init_result == RPC_E_CHANGED_MODE) {
      CoInitializeSecurity(
          nullptr,
          -1,
          nullptr,
          nullptr,
          RPC_C_AUTHN_LEVEL_DEFAULT,
          RPC_C_IMP_LEVEL_IMPERSONATE,
          nullptr,
          EOAC_NONE,
          nullptr);
    }
  }

  ~ScopedComInitializer() {
    if (initialized_) {
      CoUninitialize();
    }
  }

 private:
  bool initialized_ = false;
};

std::string VariantToString(const VARIANT& variant) {
  VARIANT copy;
  VariantInit(&copy);
  if (FAILED(VariantCopy(&copy, const_cast<VARIANT*>(&variant)))) {
    return {};
  }

  HRESULT change_type = VariantChangeType(&copy, &copy, 0, VT_BSTR);
  std::string result;
  if (SUCCEEDED(change_type) && copy.bstrVal != nullptr) {
    result = phd::Narrow(copy.bstrVal);
  }
  VariantClear(&copy);
  return result;
}

}  // namespace

namespace phd {

std::vector<WmiRow> ExecuteWmiQuery(const std::wstring& query, const std::wstring& namespace_path) {
  ScopedComInitializer com_initializer;
  Microsoft::WRL::ComPtr<IWbemLocator> locator;
  if (FAILED(CoCreateInstance(
          CLSID_WbemLocator,
          nullptr,
          CLSCTX_INPROC_SERVER,
          IID_IWbemLocator,
          reinterpret_cast<void**>(locator.GetAddressOf())))) {
    return {};
  }

  Microsoft::WRL::ComPtr<IWbemServices> services;
  if (FAILED(locator->ConnectServer(
          _bstr_t(namespace_path.c_str()),
          nullptr,
          nullptr,
          nullptr,
          0,
          nullptr,
          nullptr,
          services.GetAddressOf()))) {
    return {};
  }

  if (FAILED(CoSetProxyBlanket(
          services.Get(),
          RPC_C_AUTHN_WINNT,
          RPC_C_AUTHZ_NONE,
          nullptr,
          RPC_C_AUTHN_LEVEL_CALL,
          RPC_C_IMP_LEVEL_IMPERSONATE,
          nullptr,
          EOAC_NONE))) {
    return {};
  }

  Microsoft::WRL::ComPtr<IEnumWbemClassObject> enumerator;
  if (FAILED(services->ExecQuery(
          bstr_t(L"WQL"),
          bstr_t(query.c_str()),
          WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
          nullptr,
          enumerator.GetAddressOf()))) {
    return {};
  }

  std::vector<WmiRow> rows;
  while (true) {
    ULONG returned = 0;
    Microsoft::WRL::ComPtr<IWbemClassObject> object;
    HRESULT next_result = enumerator->Next(WBEM_INFINITE, 1, object.GetAddressOf(), &returned);
    if (FAILED(next_result) || returned == 0) {
      break;
    }

    SAFEARRAY* names = nullptr;
    if (FAILED(object->GetNames(nullptr, WBEM_FLAG_NONSYSTEM_ONLY, nullptr, &names)) ||
        names == nullptr) {
      continue;
    }

    LONG lower = 0;
    LONG upper = -1;
    SafeArrayGetLBound(names, 1, &lower);
    SafeArrayGetUBound(names, 1, &upper);

    WmiRow row;
    for (LONG index = lower; index <= upper; ++index) {
      BSTR name_bstr = nullptr;
      if (FAILED(SafeArrayGetElement(names, &index, &name_bstr)) || name_bstr == nullptr) {
        continue;
      }

      VARIANT value;
      VariantInit(&value);
      if (SUCCEEDED(object->Get(name_bstr, 0, &value, nullptr, nullptr))) {
        row[Narrow(name_bstr)] = VariantToString(value);
      }
      VariantClear(&value);
      SysFreeString(name_bstr);
    }

    SafeArrayDestroy(names);
    rows.push_back(std::move(row));
  }

  return rows;
}

}  // namespace phd
