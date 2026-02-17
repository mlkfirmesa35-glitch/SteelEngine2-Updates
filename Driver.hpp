#pragma once
#include <windows.h>
#include <cstdint>

// Definições de IOCTL (NÃO MUDAR - TEM QUE SER IGUAL AO DRIVER!)
#define IO_READ_REQUEST      CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define IO_WRITE_REQUEST     CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define IO_CHECK_REQUEST     CTL_CODE(FILE_DEVICE_UNKNOWN, 0x803, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)
#define IO_GET_BASE_REQUEST  CTL_CODE(FILE_DEVICE_UNKNOWN, 0x804, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)

class KernelDriver {
public:
    HANDLE hDriver;
    DWORD pid;

    KernelDriver() : hDriver(INVALID_HANDLE_VALUE), pid(0) {}

    // ===== INICIALIZAÇÃO - AGORA USA MSSMBIOS! =====
    bool Init() {
        // ALTERADO: \\\\.\\Null ? \\\\.\\mssmbios
        hDriver = CreateFileA("\\\\.\\mssmbios",
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            NULL, OPEN_EXISTING, 0, NULL);

        if (hDriver == INVALID_HANDLE_VALUE) {
            // Fallback: tenta também com Null (caso um dia funcione)
            hDriver = CreateFileA("\\\\.\\Null",
                GENERIC_READ | GENERIC_WRITE,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                NULL, OPEN_EXISTING, 0, NULL);
        }

        return hDriver != INVALID_HANDLE_VALUE;
    }

    // ===== VERIFICA SE O HOOK ESTÁ RESPONDENDO =====
    bool CheckConnection() const {
        if (hDriver == INVALID_HANDLE_VALUE) return false;
        DWORD bytes;
        return DeviceIoControl(hDriver, IO_CHECK_REQUEST,
            NULL, 0, NULL, 0, &bytes, NULL);
    }

    // ===== OBTÉM BASE ADDRESS DO PROCESSO =====
    uintptr_t GetBaseAddress() const {
        if (hDriver == INVALID_HANDLE_VALUE || pid == 0) return 0;

        struct {
            int32_t process_id;
            uintptr_t address;
            uintptr_t buffer;
            size_t size;
        } req = { static_cast<int32_t>(pid), 0, 0, 0 };

        DWORD bytes;
        DeviceIoControl(hDriver, IO_GET_BASE_REQUEST,
            &req, sizeof(req), &req, sizeof(req), &bytes, nullptr);

        return req.address;
    }

    // ===== LEITURA DE MEMÓRIA =====
    template <typename T>
    T Read(uintptr_t address) const {
        T buffer{};
        if (hDriver == INVALID_HANDLE_VALUE || pid == 0) return buffer;

        struct {
            int32_t process_id;
            uintptr_t address;
            uintptr_t buffer;
            size_t size;
        } req = {
            static_cast<int32_t>(pid),
            address,
            reinterpret_cast<uintptr_t>(&buffer),
            sizeof(T)
        };

        DeviceIoControl(hDriver, IO_READ_REQUEST,
            &req, sizeof(req), &req, sizeof(req), nullptr, nullptr);

        return buffer;
    }

    // ===== ESCRITA DE MEMÓRIA =====
    template <typename T>
    bool Write(uintptr_t address, T value) {
        if (hDriver == INVALID_HANDLE_VALUE || pid == 0) return false;

        struct {
            int32_t process_id;
            uintptr_t address;
            uintptr_t buffer;
            size_t size;
        } req = {
            static_cast<int32_t>(pid),
            address,
            reinterpret_cast<uintptr_t>(&value),
            sizeof(T)
        };

        DWORD bytes;
        return DeviceIoControl(hDriver, IO_WRITE_REQUEST,
            &req, sizeof(req), nullptr, 0, &bytes, nullptr);
    }

    // ===== FECHA CONEXÃO =====
    void Close() {
        if (hDriver != INVALID_HANDLE_VALUE) {
            CloseHandle(hDriver);
            hDriver = INVALID_HANDLE_VALUE;
        }
        pid = 0;
    }
};

// Instância global (definida no Driver.cpp)
extern KernelDriver Driver;