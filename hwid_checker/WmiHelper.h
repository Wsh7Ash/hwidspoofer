#pragma once
#include <string>
#include <vector>

namespace WmiHelper {
    bool Initialize();
    void Cleanup();
    std::vector<std::string> QueryWmi(const std::wstring& query, const std::wstring& field);
}
