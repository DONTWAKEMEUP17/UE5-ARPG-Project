# 最小 C++ 模块：第一阶段

当前分支：`codex/player-stats-cpp`。迁移前检查点：`c167ee3`。

此阶段只添加模块入口和构建规则，没有添加属性类、替换组件、重设 Blueprint 父类或改动玩法。已有 Blueprint 继续负责所有玩法。

## 文件的作用

| 文件 | 作用 |
|---|---|
| `Source/SaveMyRPG/SaveMyRPG.cpp` | 使用 IMPLEMENT_PRIMARY_GAME_MODULE 注册主游戏模块；启动时输出 `SaveMyRPG C++ module loaded.`，用于验证。 |
| `Source/SaveMyRPG/SaveMyRPG.Build.cs` | UnrealBuildTool 的模块规则，声明 Core / CoreUObject / Engine 依赖和 PCH 策略。它是 C# 构建配置，不是玩法代码。 |
| `Source/SaveMyRPG.Target.cs` | 定义 Game 构建目标，供以后构建游戏程序使用。 |
| `Source/SaveMyRPGEditor.Target.cs` | 定义 Editor 构建目标，日常源码开发使用。 |
| `SaveMyRPG.uproject` 的 Modules | 声明 Runtime 类型的 SaveMyRPG 模块，在 Default 阶段加载；保留原有插件配置。 |

目前没有需要独立声明的玩法类，因此没有额外的 .h 文件。下一阶段加入属性组件时再增加头文件、反射声明和实现。

## 编译

在 PowerShell 中，从项目根目录执行（路径按本机配置）：

```powershell
& 'F:/UE5/UE_5.4/Engine/Build/BatchFiles/Build.bat' SaveMyRPGEditor Win64 Development 'F:/UE5_project/SaveMyRPG/SaveMyRPG.uproject' -WaitMutex -NoHotReloadFromIDE -NoXGE -MaxParallelActions=2
```

本阶段采用关闭 Editor 后完整构建，再重新打开的方式。没有使用 Live Coding 来验证新模块。

## VS Code

UBT 已为正式项目生成 `SaveMyRPG.code-workspace` 和 `.vscode` 中的 IntelliSense 配置。它们是本机生成文件，由 Git 忽略；可在 VS Code 中选择“文件 → 从文件打开工作区”。不要把独立 Smoke 测试项目的配置直接复制过来。

## Git 与 UE 右下角版本控制

项目根目录有 `.git` 仓库。本次使用终端 git 命令操作，不依赖 UE 内置版本控制界面。VS Code 的 Source Control 面板也可以操作同一个仓库。UE 右下角界面是另一种集成入口，不是使用 GitHub 的前提。

- `git status`：查看当前分支及修改。
- `git diff`：查看普通文本差异；地图/Blueprint 二进制无法像代码一样逐行比较。
- `git add <具体文件>`：挑选要提交的文件。
- `git commit -m "说明"`：在本地记录版本。
- `git push -u origin codex/player-stats-cpp`：明确需要时，将此分支推送到 GitHub。提交本地不等于已经上传。

Content 使用 Git LFS。提交代码、构建规则和资源；不提交 Binaries / Intermediate / Saved / DerivedDataCache。其他机器拉取后，需要工具链并重新编译模块。

## 已验证与限制

Editor 构建成功，MSVC 14.38 / SDK 22621，生成 `UnrealEditor-SaveMyRPG.dll`。Game 打包目标尚未单独构建；未进行 Play-in-Editor 玩法验证。

第一次使用无渲染 Editor 命令模式，模块成功加载；ThirdPersonMap（59 Actors）和 Desert（65 Actors）均能加载，脚本未保存资源。整体退出码 1 来自此前已有的 8 个加载错误和 11 个警告（任务结构体、水体碰撞配置及旧输入映射等），不应当描述为整项目零错误通过。

随后正常打开带界面的 Editor 验证再次启动。日志位于本地忽略目录 `RecoveryTest/ModuleValidation/`。未保存地图，未自动开始游戏。

后续属性组件迁移应另立检查点，先验证独立逻辑，再逐步接入角色、UI 和存档。

第二次带界面启动已完成：日志再次出现模块加载标记，Desert 地图加载结束并完成初始化；内置 MapCheck 为 0 错误/0 警告（这不抵消启动时已有的任务结构体/水体错误）。编辑器保持打开，未触发 Play 或资源保存。VS Code 项目生成退出码 0。

下一阶段已增加独立属性组件，尚未接入 Blueprint，见 [RPGStatsComponent 阅读指南](RPG_STATS_COMPONENT.md)。前述“没有属性类”描述的是最小模块检查点。
