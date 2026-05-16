#pragma once

#include <string>

namespace phd {

std::string Narrow(const std::wstring& value);
std::wstring Widen(const std::string& value);

}  // namespace phd
