// Release x64模式下编译

#include <iostream>

#include "DriverRunningStatusCheck.h"

DWORD main(int argc, char* argv[])
{
    const auto driverName = "HoYoProtect";
    const auto driverRunningStatusCheck = std::make_unique<DriverRunningStatusCheck>(driverName);
    const auto statusCode = driverRunningStatusCheck->Check();
    char temp;
    std::cout << "Administrator privileges are required. Please confirm in the pop-up window of user account control" <<
        '\n';
    std::cout << "press any key to exit" << '\n';
    std::cin >> temp;
    return statusCode;
}
