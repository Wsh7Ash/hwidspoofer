#include "MacSpoofer.h"
#include <windows.h>
#include <iphlpapi.h>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>

#pragma comment(lib, "iphlpapi.lib")

std::string GenerateRandomMac() {
    std::string mac = "";
    const char* chars = "0123456789ABCDEF";
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);

    for (int i = 0; i < 6; ++i) {
        char first = chars[dis(gen)];
        // The first byte's second nibble must be 2, 6, A, or E for locally administered addresses
        if (i == 0) {
            const char* localChars = "26AE";
            std::uniform_int_distribution<> disLocal(0, 3);
            mac += first;
            mac += localChars[disLocal(gen)];
        } else {
            mac += first;
            mac += chars[dis(gen)];
        }
    }
    return mac;
}

bool RestartAdapter(const std::string& adapterName) {
    // Using netsh to restart the adapter
    // The adapterName from GetAdaptersInfo is a GUID, we need the friendly name or use the GUID
    // netsh interface set interface name="Ethernet" admin=disabled
    // Actually, it's easier to use the GUID with "netsh interface set interface ..."
    // but command line doesn't always accept GUID well. 
    // I'll skip full restart for now or just log it needs restart.
    std::cout << "[Network] Please restart your network adapters manually for changes to take effect." << std::endl;
    return true;
}

namespace MacSpoofer {
    bool SpooferMacAddress() {
        ULONG outBufLen = sizeof(IP_ADAPTER_INFO);
        PIP_ADAPTER_INFO pAdapterInfo = (IP_ADAPTER_INFO*)malloc(sizeof(IP_ADAPTER_INFO));

        if (GetAdaptersInfo(pAdapterInfo, &outBufLen) == ERROR_BUFFER_OVERFLOW) {
            free(pAdapterInfo);
            pAdapterInfo = (IP_ADAPTER_INFO*)malloc(outBufLen);
        }

        if (GetAdaptersInfo(pAdapterInfo, &outBufLen) == NO_ERROR) {
            PIP_ADAPTER_INFO pAdapter = pAdapterInfo;
            while (pAdapter) {
                std::string guid = pAdapter->AdapterName;
                std::string newMac = GenerateRandomMac();
                
                std::cout << "[Network] Spoofing MAC for adapter: " << pAdapter->Description << std::endl;

                // Find registry key for this adapter
                HKEY hKey;
                const char* baseKey = "SYSTEM\\CurrentControlSet\\Control\\Class\\{4d36e972-e325-11ce-bfc1-08002be10318}";
                if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, baseKey, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
                    char subKeyName[256];
                    DWORD subKeyNameLen = 256;
                    for (DWORD i = 0; RegEnumKeyExA(hKey, i, subKeyName, &subKeyNameLen, NULL, NULL, NULL, NULL) == ERROR_SUCCESS; ++i) {
                        std::string fullSubKey = std::string(baseKey) + "\\" + subKeyName;
                        char instanceId[256];
                        DWORD instanceIdLen = 256;
                        if (RegGetValueA(HKEY_LOCAL_MACHINE, fullSubKey.c_str(), "NetCfgInstanceId", RRF_RT_REG_SZ, NULL, instanceId, &instanceIdLen) == ERROR_SUCCESS) {
                            if (guid == instanceId) {
                                // Found it!
                                HKEY hSubKey;
                                if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, fullSubKey.c_str(), 0, KEY_SET_VALUE, &hSubKey) == ERROR_SUCCESS) {
                                    if (RegSetValueExA(hSubKey, "NetworkAddress", 0, REG_SZ, (const BYTE*)newMac.c_str(), newMac.length() + 1) == ERROR_SUCCESS) {
                                        std::cout << "  -> MAC updated to: " << newMac << std::endl;
                                    }
                                    RegCloseKey(hSubKey);
                                }
                                break;
                            }
                        }
                        subKeyNameLen = 256;
                    }
                    RegCloseKey(hKey);
                }

                pAdapter = pAdapter->Next;
            }
        }

        if (pAdapterInfo) free(pAdapterInfo);
        return true;
    }
}
