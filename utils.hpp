#pragma once
#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include <cstdint>

namespace utils {
    std::vector<uint8_t> ReadFileToBytes(const std::string& filename);
    std::string GetLastErrorAsString();
    uint64_t GetKernelModuleAddress(const std::string& module_name);
    uint64_t GetSymbolAddress(const std::string& symbol_name);
    bool IsAdmin();
    bool IsSecureBootEnabled();
    bool EnableTestMode();
    std::wstring GetTempFilePath(const std::wstring& prefix);
    void SecureDelete(const std::wstring& path);
}