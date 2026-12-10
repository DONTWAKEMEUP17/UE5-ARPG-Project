# UE 5.4 / VS Code C++ 开发环境

配置完成时间：2026-12-09（America/Tijuana）。没有向 SaveMyRPG 添加 C++ 模块或迁移蓝图。

## 已安装和确认

- VS Code：`D:/VSCode/Microsoft VS Code`；已有 Microsoft C/C++ 扩展。
- Visual Studio 2022 **Build Tools**：`D:/BuildTools2022`，17.14.46；没有安装完整 Visual Studio IDE。
- UE 5.4 首选 MSVC：工具目录 `14.38.33130`，UBT 报告编译工具版本 `14.38.33145`。安装器也带入了 14.44；UBT 实测自动选中 14.38。
- Windows SDK：`10.0.22621.0`，位于 `C:/Program Files (x86)/Windows Kits/10`。
- .NET Framework 4.8 SDK 和 Targeting Pack：补齐 UE Editor / SwarmInterface 的构建依赖。
- UE 自带 .NET SDK：`6.0.302`。不需要把它与 .NET Framework SDK 混淆。
- 安装成功，安装状态未要求重启。最初 C 盘默认安装因空间检查失败，随后改在 D 盘安装成功。

## 实际验证结果

独立测试项目：`RecoveryTest/DevEnvironment/UE54CppSmoke/UE54CppSmoke.uproject`。

1. `UE54CppSmokeEditor Win64 Development` 构建成功，退出码 0。
2. UnrealHeaderTool 生成包含 UCLASS / UPROPERTY / UFUNCTION 的反射代码成功。
3. 编译并链接 `UnrealEditor-UE54CppSmoke.dll` 成功。
4. UE 5.4.4 命令模式加载模块成功。
5. Python 调用反射系统创建 `SmokeStatsComponent`，读取 `health` 和调用 `get_health()` 均为 100。
6. 模块验证命令结果：0 errors / 0 warnings，退出码 0。
7. UBT 生成 VS Code workspace、编译命令数据库、IntelliSense 与调试配置成功。未人工操作 VS Code 验证代码提示/断点界面。

测试项目是开发环境验证样例，不是正式 RPG 属性系统。全部样例、安装器和测试日志位于被 Git 忽略的 RecoveryTest 下。

## 如何使用

在 VS Code 中通过“文件 → 从文件打开工作区”打开：

`RecoveryTest/DevEnvironment/UE54CppSmoke/UE54CppSmoke.code-workspace`

打开 `Source/UE54CppSmoke/SmokeStatsComponent.h`。按 Ctrl+Shift+B 并选择 `Build UE54CppSmoke Editor` 可构建测试项目。若工作区有多个构建任务，以此名称的任务为准。

正式游戏继续使用根目录 `SaveMyRPG.uproject`。属性迁移尚未开始；下一步应创建独立分支、添加最小项目模块并完整构建，再接入属性组件。生成 VS Code 项目配置时沿用 UBT 的生成方式，不要把测试项目的绝对路径配置直接复制给游戏项目。

首轮模块/反射声明改动建议关闭 UE Editor 后完整构建，再重新打开项目。不要仅依赖 Live Coding 验证新增类、模块和反射声明。

## 证据与重装配置

本地 `RecoveryTest/DevEnvironment/` 中：

- `smoke-build.log`：成功编译日志。
- `module-load.log`：UE 模块加载日志。
- `module_result.json`：反射对象和函数检查结果。
- `ue54-buildtools.vsconfig`：所选构建组件清单。
- `verify_module.py`：模块验证脚本。

## 剩余限制

C 盘仍然空间偏紧（安装后约 2 GB 左右，可能变化）。模块加载时 UE Zen 缓存返回过 HTTP 507 / 空间不足响应，未影响本次构建和反射验证。后续应先检查 C 盘空间，再决定清理哪些文件或将 UE 缓存迁移到其他盘；本次没有擅自删除文件、迁移缓存或更改全局缓存配置。

本次未修改游戏的 .uproject、Content 或既有 DefaultEngine.ini。该配置文件以及三个蓝图导出文本在环境配置前已有本地变更；保留原样。本文档未自动提交或推送 GitHub。
