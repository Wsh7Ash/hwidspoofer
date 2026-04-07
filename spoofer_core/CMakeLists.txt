project(spoofer_core)

add_executable(spoofer_core 
    main.cpp 
    RegistrySpoofer.cpp
    MacSpoofer.cpp
    VolumeSpoofer.cpp
    Utils.cpp
)

target_link_libraries(spoofer_core advapi32 rpcrt4 iphlpapi)
