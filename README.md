# DetectRunningStatusOfSpecificKernelDriver

Windows C++ 小工具：请求管理员权限后，通过服务控制管理器检查指定内核驱动是否正在运行。

默认检查的驱动服务名为 `HoYoProtect`，可在 `DetectRunningStatusOfSpecificKernelDriver.cpp` 中调整。

## 构建

使用 Visual Studio、Windows SDK 和项目指定的 MSVC `v145` 工具集打开解决方案或 `.vcxproj`，然后选择 Win32 或 x64 配置构建。
