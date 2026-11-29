#include "DriverRunningStatusCheck.h"

const wchar_t* DriverRunningStatusCheck::StringToWchar_T(const std::string& s)
{
    const char* const source = s.c_str();
    // 要包含结束字符\0，所以加一
    const size_t charNum = s.size() + 1;
    const wchar_t* dest = new wchar_t[charNum];
    // 字符串复制
    // C++17新语法：变量可以在if语句中初始化
    if (const errno_t errorCode = mbstowcs_s(nullptr, const_cast<wchar_t*>(dest), charNum, source,_TRUNCATE); errorCode
        != 0)
    {
        MessageBox(nullptr, _T("字符串转换出错"), _T("错误"), MB_OK);
        throw std::exception("字符串转换出错", errorCode);
    }
    return dest;
}

DriverRunningStatusCheck::DriverRunningStatusCheck(const std::string& driverName)
{
    _driverName = StringToWchar_T(driverName);
}

bool DriverRunningStatusCheck::IsDriverRunning() const
{
    const SC_HANDLE scManagerHandler = OpenSCManager(nullptr, nullptr,SC_MANAGER_CONNECT);
    if (scManagerHandler == nullptr) return false;
    const SC_HANDLE serviceHandler = OpenService(scManagerHandler, _driverName,SERVICE_QUERY_STATUS);
    if (serviceHandler == nullptr)
    {
        CloseServiceHandle(scManagerHandler);
        return false;
    }
    SERVICE_STATUS serviceStatus;
    if (!QueryServiceStatus(serviceHandler, &serviceStatus))
    {
        CloseServiceHandle(serviceHandler);
        CloseServiceHandle(scManagerHandler);
        return false;
    }
    CloseServiceHandle(serviceHandler);
    CloseServiceHandle(scManagerHandler);
    return serviceStatus.dwCurrentState == SERVICE_RUNNING;
}

DWORD DriverRunningStatusCheck::Cleanup(const PSID administratorsGroup, const DWORD errorCode)
{
    if (administratorsGroup != nullptr) FreeSid(administratorsGroup);
    return errorCode;
}


DWORD DriverRunningStatusCheck::Check() const
{
    BOOL isRunAsAdmin = false;
    DWORD errorCode = ERROR_SUCCESS;
    PSID administratorsGroup = nullptr;

    SID_IDENTIFIER_AUTHORITY windowsNtAuthority = SECURITY_NT_AUTHORITY;
    if (!AllocateAndInitializeSid(&windowsNtAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0,
                                  0,
                                  0, 0, &administratorsGroup))
    {
        errorCode = GetLastError();
        return Cleanup(administratorsGroup, errorCode);
    }

    if (!CheckTokenMembership(nullptr, administratorsGroup, &isRunAsAdmin))
    {
        errorCode = GetLastError();
        return Cleanup(administratorsGroup, errorCode);
    }

    if (!isRunAsAdmin)
    {
        TCHAR szPath[MAX_PATH];
        if (GetModuleFileName(nullptr, szPath, MAX_PATH) == 0) return true;

        SHELLEXECUTEINFO sei;
        sei.cbSize = sizeof(sei);
        sei.lpVerb = _T("runas");
        sei.lpFile = szPath;
        sei.nShow = SW_NORMAL;

        return !ShellExecuteEx(&sei) ? true : false;
    }

    if (IsDriverRunning())
    {
        MessageBox(nullptr, _T("驱动已启动"), _T("提示"), MB_OK);
    }
    else
    {
        MessageBox(nullptr, _T("驱动未启动"), _T("提示"), MB_OK);
    }
    return errorCode;
}
