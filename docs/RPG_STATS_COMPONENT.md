# RPGStatsComponent：独立属性组件

此阶段只写 C++ 组件和独立验证脚本；没有给角色或任何现有 Blueprint 添加组件，没有重设父类，也没有修改存档格式。

## 先读 .h：组件对外提供什么

文件：`Source/SaveMyRPG/RPGStatsComponent.h`。

1. `#pragma once` 避免同一个头文件重复包含。
2. `CoreMinimal.h` 提供 UE 基础类型；`ActorComponent.h` 提供组件基类。
3. `RPGStatsComponent.generated.h` 是 UnrealHeaderTool 生成的反射代码入口，必须是最后一个 include；不要手写这个生成文件。
4. `DECLARE_DYNAMIC_MULTICAST_DELEGATE...` 声明事件通知的参数。多个 Blueprint 可以监听，不需要组件知道它们是谁。
5. `UCLASS` / `GENERATED_BODY` 让 UE 反射系统认识这个类；`BlueprintSpawnableComponent` 允许以后在编辑器添加它，但当前并没有添加到任何角色。
6. `SAVEMYRPG_API` 让模块中的类可以被其他模块使用。`URPGStatsComponent` 继承 `UActorComponent`。
7. `BlueprintPure` 用于读值；`BlueprintCallable` 用于扣血、恢复、获得经验等操作。
8. `BlueprintAssignable` 允许未来的 UI/角色 Blueprint 绑定事件。
9. private 中的 `UPROPERTY` 保存状态，BlueprintReadOnly 允许读取但不能直接写入。修改必须经过函数。VisibleAnywhere 是可见，不是 EditAnywhere；本版暂不开放默认值调参。

`.h` 是接口和数据定义；一般不在这里放大段计算。简短 getter 返回一个字段，因此直接写在头文件中。

## 再读 .cpp：函数怎样完成计算

文件：`Source/SaveMyRPG/RPGStatsComponent.cpp`。

- 构造函数关闭 Tick：属性只在函数调用时改变，不需要每帧执行。
- 输入检查拒绝负数、0、NaN 和无穷大，不用负伤害代替治疗。
- `DecreaseHealth` 扣血并限制到 0；返回当前操作后是否死亡。死亡通知只在从存活变为耗尽时发出。
- `IncreaseHealth` 恢复到最大值为止。独立组件允许从 0 恢复；是否允许复活是未来角色接入时要决定的策略。
- `IncreaseMaxHealth` 只增加上限，不自动补满生命；即使当前值没变，上限变化也通知 UI。
- 体力函数同理。`DecreaseStamina` 返回的是是否耗尽，不是能否支付完整费用；不足时会扣光，动作能否开始由后续角色逻辑决定。
- `IncreaseXP` 保留剩余经验，返回本次提升的等级数。
- 所有通知都通过 Broadcast 发出；组件不获取 HUD、不播放音效、不访问角色蓝图。

## 明确的初始值和规则

| 项目 | 当前定义 |
|---|---|
| 当前/最大生命 | 100 / 100 |
| 当前/最大体力 | 100 / 100 |
| 当前 XP / 门槛 | 0 / 100 |
| 初始等级 | 暂定 1，尚未由旧 Blueprint 默认值确认 |
| 每级门槛增量 | 150 |
| 升级溢出经验 | 保留；一次可升多级 |
| 升级通知 | 每次经验奖励发一次总变化，例如 1 → 3；不会强制播放两次动画 |
| 类型 | 生命/体力 float，经验 double（支持旧蓝图中的小数经验），等级 int32 |
| 存档、复制、联网、自动恢复 | 本阶段未实现 |

与旧图的有意差异：生命/体力不再低于 0；非法/负数增量被拒绝；升级保留 XP。这些是新独立组件的定义，接入前需比较。没有直接增加等级的接口，避免绕过经验规则；若奖励等级确有需要，后续单独设计。

## 连续升级计算

可以先用最直观的循环理解：经验够一层，就减去这一层门槛，等级 +1，下一层门槛 +150，再检查一次。

例：0/100 获得 400 → 先花 100，再花 250 → 等级 1 → 3，剩 50，下一级需要 400。

实现使用同一规则的累计公式：升 n 级的总消耗为 `n * 当前门槛 + 150 * n * (n - 1) / 2`。通过二分查找确定 n，避免极大经验奖励导致长循环。等级受 int32 最大值限制，到达后保留经验，不发生整数溢出。这部分可等理解普通循环后再阅读。

## 验证方法

`Tests/verify_rpg_stats.py` 在 UE PythonScript 命令模式运行，创建临时 UObject 组件，不创建/保存资源，也不加载现有角色来接入组件。

覆盖初始值、扣血/恢复/上限、死亡事件不重复、体力耗尽事件、经验溢出、多级升级、整门槛、小数经验、非法输入、100 次奖励与简单逐级算法对照、极大经验奖励。

命令示例（先关闭编辑器并完成 Editor 构建）：

```powershell
& 'F:/UE5/UE_5.4/Engine/Binaries/Win64/UnrealEditor-Cmd.exe' 'F:/UE5_project/SaveMyRPG/SaveMyRPG.uproject' -run=pythonscript '-script=F:/UE5_project/SaveMyRPG/Tests/verify_rpg_stats.py' -EnablePlugins=PythonScriptPlugin -unattended -nullrhi -nosound -nosplash -nop4 '-abslog=F:/UE5_project/SaveMyRPG/RecoveryTest/ModuleValidation/stats-test.log'
```

必须同时检查脚本结果 JSON/断言和引擎日志。原项目 Water 碰撞配置可能让命令整体退出非零，不能因此忽略测试异常，也不能把脚本成功说成整个项目没有错误。

## 当前验证状态

UnrealHeaderTool 和 C++ 编译通过。首次链接被仍打开的编辑器占用 DLL 阻止，用户正常关闭后重新链接成功（构建退出码 0）。独立测试全部通过，结果保存在 `RecoveryTest/ModuleValidation/stats-test-result.json`；测试命令整体退出码为 1，仅因原有 Water 碰撞配置缺失，脚本本身执行成功，无断言异常。没有加载或保存现有地图/Blueprint，没有把新组件接入任何 Actor。


## 独立 Blueprint / 血条测试检查点

开发者完成并手动确认了按键扣血/恢复、屏幕打印以及 Progress Bar 随数值变化。测试 Actor、Widget 和测试地图已分别编译/保存；文件检查确认了组件、OnHealthChanged、Widget 创建/显示、UpdateHealth 和 SetPercent 的引用。本次没有重新进行自动化 UI 操作或完整游戏回归，手动运行结果来自开发者确认。

| 资源 | 职责 |
|---|---|
| `Content/Tests/BP_StatsTestActor.uasset` | 持有独立 RPGStatsComponent，接收测试按键，绑定生命变化并驱动测试界面。 |
| `Content/Tests/WB_StatsTest.uasset` | 独立血条界面，UpdateHealth 计算生命比例并调用 HealthBar 的 SetPercent。 |
| `Content/Tests/L_StatsTest.umap` | 隔离测试关卡，包含测试 Actor。 |

在 UE 5.4.4 中先编译项目的 SaveMyRPGEditor 目标，再打开 L_StatsTest，以 Selected Viewport Play 运行并点击游戏画面。H 扣除 25 生命，J 恢复 25；初始满血，生命变化驱动打印和血条。角色正式接入、存档迁移、多人复制等仍未进行。

这些 .uasset / .umap 使用 Git LFS。只在开发分支保存此检查点，不自动合并到 master；旧地图恢复历史保留。


## 属性快照与独立 C++ 存读档

`FRPGStatsSnapshot` 是 BlueprintType 结构体，保存当前/最大生命、当前/最大体力、当前/最大经验与等级。`GetStatsSnapshot` 返回副本；`RestoreStats` 先校验整个快照，非法数据返回 false，不修改任何属性。有效恢复一次性写入全部数值并通知生命、体力和经验刷新，不重播死亡/体力耗尽/升级表现。等级 UI 可在经验刷新通知后调用 GetLevel。

新增文件：`RPGStatsSnapshot.h`、`RPGStatsSaveGame.h`、`RPGStatsSaveLibrary.h/.cpp`。存档职责在函数库，属性组件本身没有文件访问。SaveVersion 当前为 1；拒绝其他版本和类型，不尝试自动迁移。

可在 Blueprint 搜索 `Save Stats` / `Load Stats`，Component 接 C++ 属性组件，SlotName 使用 `RPGStats_Cpp`，UserIndex 0。它们返回 bool；失败不能当成成功。工具明确拒绝旧 `save1` 槽、空名字和路径分隔符，并在覆盖前确认已有存档是相同格式。新格式只含属性，不含装备、任务、位置或世界数据。现有 Blueprint GameMode 的存读档尚未替换。

验证：Editor 构建退出码 0；原有 10 组测试加上 6 组快照/持久化测试全部通过，包括副本隔离、恢复的原子拒绝、恢复不重播表现、磁盘往返、缺失/其他类型存档拒绝、save1 保护。临时测试槽随机命名，测试结束已删除，旧 save1 未修改。未知 SaveVersion 拒绝分支有代码检查，本次没有通过反射修改只读版本字段做运行测试。测试引擎整体退出码 1，来自原有 Water 碰撞错误；另有一次预期的缺失测试槽读取警告。独立测试结果不是完整游戏回归。

测试方法修正：UE Python 对结构体 NaN 编辑未实际写入，改用确认读回成功的 Infinity/越界值；保持存档版本元数据只读，最终使用 UE 支持的 SaveGame API 创建其他类型临时存档，未保留对存档字节的修改代码。失败测试会写入 passed=false，避免沿用旧成功 JSON。

## 下一阶段：玩家接入尚未完成

先从玩家生命值链路接入并验证，再迁移体力、经验、旧 HUD 和正式存档调用。不要在保留旧扣血的同时再调用 C++ 扣血，也不要仅添加组件就宣称迁移完成。旧 BPC_PlayerStats 还被 AI/Dummy/GameMode 引用，不能直接删除。为了避免旅行前扩大故障范围，可先在测试地图验证角色副本，再决定替换正式角色。

当前可用于作品集的事实：已实现事件驱动 C++ 属性组件、保留剩余经验的连续升级、独立属性存读档；已通过自动化测试和独立 Blueprint/UMG 手动演示。尚不能声称完整玩家迁移或战斗核心 C++ 改造已完成。


## 玩家生命接入检查点（2026-12-10）

已保存玩家 CppStats 组件、AnyDamage 转接、健康事件到原 HUD 的百分比/文字更新，以及旧 BPC_PlayerStats 的 UseCppHealthUI 开关。开发者观察到原先的 70 初始值与 C++ 值竞争，修正玩家初始化分支后报告已正常。AI/Dummy 的旧 UI 路径保留。

这是部分生命/HUD 迁移。没有声明死亡、所有治疗/上限入口或完整游戏回归通过。体力、XP 和原 GameMode/SaveGame 仍需接入，不能删除旧组件。旧调查/导出文件反映早期状态，以此最新段落和 README 当前状态表为准。

独立测试的 K/L 存读档和血条恢复已由开发者手动确认；玩家正式存读档仍不是同一件事。最终 RPG 展示视频加入 docs/media，包含 Animals 3-12 秒、Desert 黄昏入夜和系统概览卡；原始视频未上传，未把早期 Blueprint 录屏标成 C++ 迁移录像。
