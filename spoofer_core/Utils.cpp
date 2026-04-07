#include "Utils.h"
#include <windows.h>
#include <rpc.h>
#include <iostream>

#pragma comment(lib, "rpcrt4.lib")

namespace Utils {
    std::string GenerateRandomGuid() {
        UUID uuid;
        UuidCreate(&uuid);
        unsigned char* str;
        UuidToStringA(&uuid, &str);
        std::string result((char*)str);
        RpcStringFreeA(&str);
        return result;
    }

    bool IsAdmin() {
        BOOL isAdmin = FALSE;
        PSID adminGroup;
        SID_IDENTIFIER_AUTHORITY ntAuthority = SECURITY_NT_AUTHORITY;
        if (AllocateAndInitializeSid(&ntAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID,
                                     DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0, 0, 0, &adminGroup)) {
            CheckTokenMembership(NULL, adminGroup, &isAdmin);
            FreeSid(adminGroup);
        }
        return isAdmin;
    }
}
