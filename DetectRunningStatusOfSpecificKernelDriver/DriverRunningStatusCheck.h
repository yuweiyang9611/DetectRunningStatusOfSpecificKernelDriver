#pragma once
#include <string>
#include<windows.h>
#include <tchar.h>

class DriverRunningStatusCheck
{
private:
    const wchar_t* _driverName;

public:
    explicit DriverRunningStatusCheck(const std::string& driverName);

private:
    [[nodiscard]] bool IsDriverRunning() const;
    static DWORD Cleanup(const PSID administratorsGroup, const DWORD errorCode);
    static const wchar_t* StringToWchar_T(const std::string& s);

public:
    [[nodiscard]] DWORD Check() const;
};
