# HWID Spoofer

A Windows-based Hardware ID (HWID) spoofer written in C++ that modifies various system identifiers to help maintain privacy and bypass hardware-based restrictions.

## Features

- **Registry Spoofer**: Modifies MachineGuid and HwProfileGuid in Windows Registry
- **MAC Address Spoofer**: Changes network adapter MAC addresses
- **Volume Serial Spoofer**: Modifies disk volume serial numbers
- **HWID Checker**: Utility to view current hardware identifiers

## Project Structure

```
HWID Spoofer/
├── CMakeLists.txt          # Main CMake configuration
├── README.md               # This file
├── .gitignore              # Git ignore file
├── hwid_checker/           # HWID checking utility
│   ├── main.cpp
│   ├── WmiHelper.h
│   └── WmiHelper.cpp
└── spoofer_core/           # Main spoofer application
    ├── main.cpp
    ├── Utils.h
    ├── Utils.cpp
    ├── RegistrySpoofer.h
    ├── RegistrySpoofer.cpp
    ├── MacSpoofer.h
    ├── MacSpoofer.cpp
    ├── VolumeSpoofer.h
    └── VolumeSpoofer.cpp
```

## Requirements

- Windows operating system
- CMake 3.15 or higher
- C++17 compatible compiler (Visual Studio, MinGW, etc.)
- Administrator privileges (required for registry and system modifications)

## Building

1. Clone the repository:
```bash
git clone https://github.com/Wsh7Ash/hwidspoofer.git
cd hwidspoofer
```

2. Create build directory:
```bash
mkdir build
cd build
```

3. Configure with CMake:
```bash
cmake ..
```

4. Build the project:
```bash
cmake --build .
```

## Usage

### HWID Checker
Run the checker utility to view current hardware identifiers:
```bash
./hwid_checker/hwid_checker.exe
```

This will display:
- Motherboard serial number
- Disk drive serial numbers
- Processor ID
- Volume serial numbers
- Network adapter MAC addresses
- Registry identifiers (MachineGuid, HwProfileGuid)

### HWID Spoofer
Run the spoofer to modify hardware identifiers (requires Administrator privileges):
```bash
./spoofer_core/spoofer_core.exe
```

The spoofer will:
1. Verify administrator privileges
2. Spoof registry identifiers (MachineGuid, HwProfileGuid)
3. Spoof network adapter MAC addresses
4. Spoof disk volume serial numbers

⚠️ **Important**: You may need to restart your computer or network adapters for changes to take effect.

## Safety and Legal Notice

This tool is intended for educational purposes and legitimate privacy protection only. Users are responsible for ensuring compliance with applicable laws and terms of service. The authors are not responsible for misuse of this software.

## Technical Details

### Registry Spoofer
- Modifies `HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Cryptography\MachineGuid`
- Modifies `HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Control\IDConfigDB\Hardware Profiles\0001\HwProfileGuid`

### MAC Address Spoofer
- Generates locally administered MAC addresses
- Modifies registry keys for network adapters
- Located in `SYSTEM\CurrentControlSet\Control\Class\{4d36e972-e325-11ce-bfc1-08002be10318}`

### Volume Serial Spoofer
- Modifies volume serial numbers using Windows API

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## License

This project is provided for educational purposes. Use responsibly and in accordance with applicable laws.

## Disclaimer

This software modifies system-level identifiers. Use at your own risk. Always create backups before making system changes.
