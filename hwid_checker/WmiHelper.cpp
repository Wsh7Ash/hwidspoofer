#include "WmiHelper.h"
#include <iostream>
#include <comdef.h>
#include <Wbemidl.h>

#pragma comment(lib, "wbemuuid.lib")

namespace WmiHelper {

    IWbemLocator* pLoc = NULL;
    IWbemServices* pSvc = NULL;

    bool Initialize() {
        HRESULT hres;

        hres = CoInitializeEx(0, COINIT_MULTITHREADED); 
        if (FAILED(hres)) {
            return false;
        }

        hres = CoInitializeSecurity(
            NULL, 
            -1,                          // COM authentication
            NULL,                        // Authentication services
            NULL,                        // Reserved
            RPC_C_AUTHN_LEVEL_DEFAULT,   // Default authentication 
            RPC_C_IMP_LEVEL_IMPERSONATE, // Default Impersonation  
            NULL,                        // Authentication info
            EOAC_NONE,                   // Additional capabilities 
            NULL                         // Reserved
        );

        if (FAILED(hres)) {
            CoUninitialize();
            return false;
        }

        hres = CoCreateInstance(
            CLSID_WbemLocator,             
            0, 
            CLSCTX_INPROC_SERVER, 
            IID_IWbemLocator, (LPVOID *)&pLoc);
 
        if (FAILED(hres)) {
            CoUninitialize();
            return false;
        }

        hres = pLoc->ConnectServer(
             _bstr_t(L"ROOT\\CIMV2"), // Object path of WMI namespace
             NULL,                    // User name. NULL = current user
             NULL,                    // User password. NULL = current
             0,                       // Locale. NULL indicates current
             NULL,                    // Security flags.
             0,                       // Authority (for example, Kerberos)
             0,                       // Context object 
             &pSvc                    // pointer to IWbemServices proxy
             );
    
        if (FAILED(hres)) {
            pLoc->Release();     
            CoUninitialize();
            return false;               
        }

        hres = CoSetProxyBlanket(
           pSvc,                        // Indicates the proxy to set
           RPC_C_AUTHN_WINNT,           // RPC_C_AUTHN_xxx
           RPC_C_AUTHZ_NONE,            // RPC_C_AUTHZ_xxx
           NULL,                        // Server principal name 
           RPC_C_AUTHN_LEVEL_CALL,      // RPC_C_AUTHN_LEVEL_xxx 
           RPC_C_IMP_LEVEL_IMPERSONATE, // RPC_C_IMP_LEVEL_xxx
           NULL,                        // client identity
           EOAC_NONE                    // proxy capabilities 
        );

        if (FAILED(hres)) {
            pSvc->Release();
            pLoc->Release();     
            CoUninitialize();
            return false;               
        }
        return true;
    }

    void Cleanup() {
        if (pSvc) pSvc->Release();
        if (pLoc) pLoc->Release();
        CoUninitialize();
    }

    std::vector<std::string> QueryWmi(const std::wstring& query, const std::wstring& field) {
        std::vector<std::string> results;
        if (!pSvc) return results;

        IEnumWbemClassObject* pEnumerator = NULL;
        HRESULT hres = pSvc->ExecQuery(
            bstr_t("WQL"), 
            bstr_t(query.c_str()),
            WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, 
            NULL,
            &pEnumerator);
    
        if (FAILED(hres)) {
            return results;
        }

        IWbemClassObject *pclsObj = NULL;
        ULONG uReturn = 0;
   
        while (pEnumerator) {
            HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1, &pclsObj, &uReturn);
            if(0 == uReturn) {
                break;
            }

            VARIANT vtProp;
            hr = pclsObj->Get(field.c_str(), 0, &vtProp, 0, 0);
            if (SUCCEEDED(hr)) {
                if (vtProp.vt == VT_BSTR && vtProp.bstrVal != NULL) {
                    std::wstring ws(vtProp.bstrVal, SysStringLen(vtProp.bstrVal));
                    results.push_back(std::string(ws.begin(), ws.end()));
                }
                VariantClear(&vtProp);
            }

            pclsObj->Release();
        }

        pEnumerator->Release();
        return results;
    }
}
