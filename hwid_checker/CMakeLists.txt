project(hwid_checker)

add_executable(hwid_checker main.cpp WmiHelper.cpp)

target_link_libraries(hwid_checker iphlpapi advapi32 wbemuuid ole32 oleaut32)
