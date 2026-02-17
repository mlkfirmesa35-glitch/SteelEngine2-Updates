#include "utils.hpp"
#include <windows.h>
#include <cstdint>
#include <psapi.h>
#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <random>
#include <psapi.h>
#pragma comment(lib, "psapi.lib")

namespace utils {
    std::vector<uint8_t> ReadFileToBytes(const std::string& filename) {
        std::vector<uint8_t> bytes;
        FILE* f = NULL;
        fopen_s(&f, filename.c_str(), "rb");
        if (!f) return bytes;

        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fseek(f, 0, SEEK_SET);

        bytes.resize(size);
        fread(bytes.data(), 1, size, f);
        fclose(f);

        return bytes;
    }

    std::string GetLastErrorAsString() {
        DWORD error = GetLastError();
        if (error == 0) return "";

        LPSTR buffer = nullptr;
        size_t size = FormatMessageA(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
            NULL, error, 0, (LPSTR)&buffer, 0, NULL
        );

        std::string message(buffer, size);
        LocalFree(buffer);
        return message;
    }

    uint64_t GetKernelModuleAddress(const std::string& module_name) {
        // Simplified - in production would use NtQuerySystemInformation
        return 0xFFFFF80000000000;
    }

    uint64_t GetSymbolAddress(const std::string& symbol_name) {
        // Simplified - in production would use DbgHelp or manual scanning
        return 0xFFFFF80000001000;
    }

    bool IsAdmin() {
        BOOL isAdmin = FALSE;
        PSID adminGroup = NULL;
        SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;

        if (AllocateAndInitializeSid(&NtAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
            DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
            CheckTokenMembership(NULL, adminGroup, &isAdmin);
            FreeSid(adminGroup);
        }
        return isAdmin;
    }

    bool IsSecureBootEnabled() {
        HKEY hKey;
        DWORD value = 0;
        DWORD size = sizeof(DWORD);

        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\SecureBoot\\State", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            RegQueryValueExA(hKey, "UEFISecureBootEnabled", NULL, NULL, (LPBYTE)&value, &size);
            RegCloseKey(hKey);
        }
        return value == 1;
    }

    bool EnableTestMode() {
        printf("[*] Attempting to enable test mode...\n");
        system("bcdedit /set testsigning ON > nul 2>&1");
        system("bcdedit /set nointegritychecks ON > nul 2>&1");
        return true;
    }

    std::wstring GetTempFilePath(const std::wstring& prefix) {
        wchar_t tempPath[MAX_PATH];
        wchar_t tempFile[MAX_PATH];

        GetTempPathW(MAX_PATH, tempPath);
        GetTempFileNameW(tempPath, prefix.c_str(), 0, tempFile);

        return std::wstring(tempFile);
    }

    void SecureDelete(const std::wstring& path) {
        // Overwrite file before deleting
        HANDLE hFile = CreateFileW(path.c_str(), GENERIC_WRITE, 0, NULL,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile != INVALID_HANDLE_VALUE) {
            DWORD fileSize = GetFileSize(hFile, NULL);

            // Overwrite with zeros
            std::vector<BYTE> zeros(fileSize, 0);
            DWORD written;
            WriteFile(hFile, zeros.data(), fileSize, &written, NULL);
            CloseHandle(hFile);
        }

        _wremove(path.c_str());
    }
}