#include <iostream>
#include <windows.h>
#include "Utils.h"
#include "RegistrySpoofer.h"
#include "MacSpoofer.h"
#include "VolumeSpoofer.h"

int main() {
    std::cout << "=== HWID Spoofer Core ===" << std::endl;

    if (!Utils::IsAdmin()) {
        std::cout << "[Error] This program MUST be run as Administrator!" << std::endl;
        std::cin.get();
        return 1;
    }

    std::cout << "[+] Admin privileges confirmed." << std::endl;

    std::cout << "[*] Spoofing Registry Identifiers..." << std::endl;
    RegistrySpoofer::SpooferMachineGuid();
    RegistrySpoofer::SpooferHwProfileGuid();

    std::cout << "\n[*] Spoofing Network Adapter MACs..." << std::endl;
    MacSpoofer::SpooferMacAddress();

    std::cout << "\n[*] Spoofing Disk Volume Serials..." << std::endl;
    VolumeSpoofer::SpooferVolumeId();

    std::cout << "\n[!] All operations completed." << std::endl;
    std::cout << "NOTE: You may need to restart your computer or network adapters for changes to take effect." << std::endl;
    std::cout << "Press Enter to exit." << std::endl;
    std::cin.ignore();
    std::cin.get();
    return 0;
}
