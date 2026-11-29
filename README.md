# DetectRunningStatusOfSpecificKernelDriver

Windows C++ 小工具：请求管理员权限后，通过服务控制管理器检查指定内核驱动是否正在运行。

默认检查的驱动服务名为 `HoYoProtect`，可在 `DetectRunningStatusOfSpecificKernelDriver.cpp` 中调整。

## 构建

使用 Visual Studio、Windows SDK 和项目指定的 MSVC `v145` 工具集打开解决方案或 `.vcxproj`，然后选择 Win32 或 x64 配置构建。

## 仓库说明

- 本仓库由原先的私有仓库于 **2026-11-29** 转为公开仓库。
- 原独立私有仓库创建于 **2026-07-11**（UTC：`2026-07-11T04:16:42Z`）；项目代码最早可追溯至 **2024-06-13**，最初存放在个人多项目私有仓库中，后拆分为独立仓库。
- **重置为初始提交的原因**：原提交历史中包含个人邮箱信息，且残留了原先多项目私有仓库中与本项目无关的提交记录与配置。为保护个人隐私并保持公开仓库历史整洁，在切换为 Public 前已清理无关内容并重建为单个干净的初始提交。

