#include <iostream>
#include <windows.h>
#include <iphlpapi.h>
#include <string>
#include <vector>
#include "WmiHelper.h"

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "advapi32.lib")

void PrintVolumeSerial() {
    DWORD serialNumber = 0;
    if (GetVolumeInformationA("C:\\", NULL, 0, &serialNumber, NULL, NULL, NULL, 0)) {
        std::cout << "[Disk] C:\\ Volume Serial Number: " << std::hex << std::uppercase << serialNumber << std::endl;
    } else {
        std::cout << "[Disk] Failed to get Volume Serial Number for C:\\" << std::endl;
    }
}

void PrintMACAddresses() {
    ULONG outBufLen = sizeof(IP_ADAPTER_INFO);
    PIP_ADAPTER_INFO pAdapterInfo = (IP_ADAPTER_INFO *)malloc(sizeof(IP_ADAPTER_INFO));
    
    if (GetAdaptersInfo(pAdapterInfo, &outBufLen) == ERROR_BUFFER_OVERFLOW) {
        free(pAdapterInfo);
        pAdapterInfo = (IP_ADAPTER_INFO *)malloc(outBufLen);
    }

    if (GetAdaptersInfo(pAdapterInfo, &outBufLen) == NO_ERROR) {
        PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
        while (pAdapter) {
            std::cout << "[Network] " << pAdapter->AdapterName << " (" << pAdapter->Description << ") MAC: ";
            for (UINT i = 0; i < pAdapter->AddressLength; i++) {
                if (i == (pAdapter->AddressLength - 1))
                    printf("%.2X\n", (int)pAdapter->Address[i]);
                else
                    printf("%.2X-", (int)pAdapter->Address[i]);
            }
            pAdapter = pAdapter->Next;
        }
    } else {
        std::cout << "[Network] Failed to get MAC addresses." << std::endl;
    }
    
    if (pAdapterInfo) {
        free(pAdapterInfo);
    }
}

void PrintRegistryKey(HKEY hKeyRoot, const char* subKey, const char* valueName, const char* displayName) {
    char value[256];
    DWORD value_length = 256;
    LSTATUS status = RegGetValueA(hKeyRoot, subKey, valueName, RRF_RT_REG_SZ, NULL, (PVOID)&value, &value_length);
    if (status == ERROR_SUCCESS) {
        std::cout << "[Registry] " << displayName << ": " << value << std::endl;
    } else {
        std::cout << "[Registry] Failed to read " << displayName << " (Error code: " << status << ")" << std::endl;
    }
}

void PrintWMIInfo() {
    if (WmiHelper::Initialize()) {
        auto baseBoard = WmiHelper::QueryWmi(L"SELECT SerialNumber FROM Win32_BaseBoard", L"SerialNumber");
        for (const auto& sr : baseBoard) std::cout << "[SMBIOS] Motherboard Serial: " << sr << std::endl;

        auto diskDrives = WmiHelper::QueryWmi(L"SELECT SerialNumber FROM Win32_DiskDrive", L"SerialNumber");
        for (const auto& sr : diskDrives) std::cout << "[Disk] Physical Drive Serial: " << sr << std::endl;

        auto processor = WmiHelper::QueryWmi(L"SELECT ProcessorId FROM Win32_Processor", L"ProcessorId");
        for (const auto& sr : processor) std::cout << "[CPU] Processor ID: " << sr << std::endl;

        WmiHelper::Cleanup();
    } else {
        std::cout << "[WMI] Failed to initialize WMI." << std::endl;
    }
}

int main() {
    std::cout << "--- HWID Checker ---" << std::endl;
    
    PrintWMIInfo();
    
    PrintVolumeSerial();
    
    PrintMACAddresses();
    
    PrintRegistryKey(HKEY_LOCAL_MACHINE, 
                     "SOFTWARE\\Microsoft\\Cryptography", 
                     "MachineGuid", 
                     "MachineGuid");
                     
    PrintRegistryKey(HKEY_LOCAL_MACHINE, 
                     "SYSTEM\\CurrentControlSet\\Control\\IDConfigDB\\Hardware Profiles\\0001", 
                     "HwProfileGuid", 
                     "HWProfileGuid");

    std::cout << "--------------------" << std::endl;                     
    std::cin.get();
    return 0;
}
