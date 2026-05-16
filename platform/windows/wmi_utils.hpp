#pragma once

#include <map>
#include <string>
#include <vector>

namespace phd {

using WmiRow = std::map<std::string, std::string>;

std::vector<WmiRow> ExecuteWmiQuery(
    const std::wstring& query,
    const std::wstring& namespace_path = L"ROOT\\CIMV2");

}  // namespace phd
