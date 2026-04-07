#include "RegistrySpoofer.h"
#include "Utils.h"
#include <windows.h>
#include <iostream>

bool WriteRegistryString(HKEY hKeyRoot, const char* subKey, const char* valueName, const std::string& data) {
    HKEY hKey;
    if (RegOpenKeyExA(hKeyRoot, subKey, 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        if (RegSetValueExA(hKey, valueName, 0, REG_SZ, (const BYTE*)data.c_str(), data.length() + 1) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return true;
        }
        RegCloseKey(hKey);
    }
    return false;
}

namespace RegistrySpoofer {
    bool SpooferMachineGuid() {
        std::string newGuid = Utils::GenerateRandomGuid();
        if (WriteRegistryString(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Cryptography", "MachineGuid", newGuid)) {
            std::cout << "[Registry] Successfully spoofed MachineGuid to: " << newGuid << std::endl;
            return true;
        }
        return false;
    }

    bool SpooferHwProfileGuid() {
        std::string newGuid = "{" + Utils::GenerateRandomGuid() + "}";
        if (WriteRegistryString(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\IDConfigDB\\Hardware Profiles\\0001", "HwProfileGuid", newGuid)) {
            std::cout << "[Registry] Successfully spoofed HwProfileGuid to: " << newGuid << std::endl;
            return true;
        }
        return false;
    }

    bool SpooferPcsValues() {
        // Just examples of other common identifiers
        // ProductId should be random format like XXXXX-XXXXX-XXXXX-XXXXX
        // InstallDate is a DWORD (seconds since epoch)
        return true;
    }
}
