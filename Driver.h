#pragma once
#include <windows.h>
#include <cstdint>
#include <string>

#define SHARED_MEMORY_NAME L"SteelSharedMemory"
#define SHARED_EVENT_NAME  L"SteelSharedEvent"

struct SharedCommand {
    volatile LONG Command;
    volatile LONG Status;
    uint32_t ProcessId;
    uint64_t Address;
    uint64_t Buffer;
    uint32_t Size;
    uint64_t Result;
};

class KernelDriver {
private:
    HANDLE hMapFile;
    HANDLE hEvent;
    SharedCommand* sharedMem;
    DWORD pid;

public:
    KernelDriver() : hMapFile(nullptr), hEvent(nullptr), sharedMem(nullptr), pid(0) {}

    ~KernelDriver() {
        Close();
    }

    // ===== GETTERS =====
    HANDLE GetHandle() const { return hMapFile; }
    DWORD GetPID() const { return pid; }
    bool IsConnected() const { return sharedMem != nullptr && hEvent != nullptr; }

    // ===== INICIALIZAÇÃO =====
    bool Init() {
        hMapFile = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, SHARED_MEMORY_NAME);
        if (!hMapFile) return false;

        sharedMem = (SharedCommand*)MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedCommand));
        if (!sharedMem) {
            CloseHandle(hMapFile);
            hMapFile = nullptr;
            return false;
        }

        hEvent = OpenEventW(EVENT_ALL_ACCESS, FALSE, SHARED_EVENT_NAME);
        if (!hEvent) {
            UnmapViewOfFile(sharedMem);
            CloseHandle(hMapFile);
            sharedMem = nullptr;
            hMapFile = nullptr;
            return false;
        }

        return true;
    }

    void SetPID(DWORD newPid) {
        pid = newPid;
    }

    // ===== LEITURA =====
    template<typename T>
    T Read(uint64_t address) {
        T result{};
        if (!IsConnected() || pid == 0) return result;

        sharedMem->Command = 1;
        sharedMem->Status = 0;
        sharedMem->ProcessId = pid;
        sharedMem->Address = address;
        sharedMem->Buffer = (uint64_t)&result;
        sharedMem->Size = sizeof(T);
        sharedMem->Result = 0;

        SetEvent(hEvent);
        WaitForSingleObject(hEvent, 100);

        if (sharedMem->Status == 1) return result;
        return T{};
    }

    uint64_t GetBaseAddress() {
        if (!IsConnected() || pid == 0) return 0;

        sharedMem->Command = 2;
        sharedMem->Status = 0;
        sharedMem->ProcessId = pid;
        sharedMem->Result = 0;

        SetEvent(hEvent);
        WaitForSingleObject(hEvent, 100);

        if (sharedMem->Status == 1) return sharedMem->Result;
        return 0;
    }

    void Close() {
        if (hEvent) { CloseHandle(hEvent); hEvent = nullptr; }
        if (sharedMem) { UnmapViewOfFile(sharedMem); sharedMem = nullptr; }
        if (hMapFile) { CloseHandle(hMapFile); hMapFile = nullptr; }
        pid = 0;
    }
};

extern KernelDriver Driver;