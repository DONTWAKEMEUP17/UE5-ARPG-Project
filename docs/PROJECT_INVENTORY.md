# SaveMyRPG — project investigation inventory

Investigation date: December 8, 2026. Intended use: future portfolio development, project orientation, and evidence-based resume writing.

## Project background and investigation scope

The developer reports that this primarily Blueprint-based Unreal Engine 5.4 project was developed in 2025. The project was named **SaveMyRPG** after an entire open-world map was lost the day before the final project defense. After this investigation identified `Content/Levels/Desert.umap`, **the developer confirmed that Desert is the lost map**.

That confirmation establishes the map's identity, but does not establish that the surviving file is complete, loadable, or the final pre-loss revision.

The investigation used read-only filesystem inspection, configuration, serialized asset strings and references, existing logs, local Git history, sibling-project comparisons, and archive metadata. No editor was launched, Blueprint compiled, level restored, or project asset modified. This Markdown document was subsequently requested by the developer.

Evidence terminology:

- **Confirmed:** directly observed in configuration, files, serialized names/references, logs, comparisons, or explicitly supplied by the developer.
- **Inferred:** a likely responsibility or interpretation supported by those observations; graph execution has not been verified.
- **Unresolved:** requires editor inspection, graph exports, runtime testing, or additional historical evidence.

Serialized symbols and references establish implementation evidence, not that every feature currently works or that every graph branch is reachable. Asset existence alone does not establish original authorship; vendor/demo assets are present.

## Project configuration

| Item | Confirmed evidence | Limits |
|---|---|---|
| Engine association | `SaveMyRPG.uproject`: `EngineAssociation: 5.4` | Existing editor logs identify UE 5.4.4; the original 2025 patch version is not established. |
| Startup/default map | `Config/DefaultEngine.ini`: `/Game/ThirdPerson/Maps/ThirdPersonMap.ThirdPersonMap` | Does not identify the intended final portfolio map. |
| Default GameMode | `/Game/ThirdPerson/Blueprints/BP_ThirdPersonGameMode.BP_ThirdPersonGameMode_C` | Individual maps may override it. |
| Input | Enhanced Player Input and Enhanced Input Component configured in `Config/DefaultInput.ini` | Active contexts, priorities and input consumption need graph inspection. |
| Explicit plugins | `MotionWarping`; editor-only `ModelingToolsEditorMode` | Does not enumerate all available or implicitly enabled engine plugins. |
| Rendering | Lumen-related settings, virtual shadows, DX12/SM6 configuration | Performance and visual quality were not benchmarked. |

## Main gameplay systems and important assets

Paths below are relative to `Content/` unless stated otherwise.

| System / assets | Confirmed evidence | Inferred responsibility | Remaining uncertainty |
|---|---|---|---|
| `ThirdPerson/Blueprints/BP_ThirdPersonCharacter` | References `BPC_AttackSystem`, `BPC_EquipmentSystem`, `BPC_Quest`, `BPC_PlayerStats`, input assets, HUD, montage assets and interfaces. Contains movement, interaction, damage and save/load symbols. | Central player coordinator for movement, interaction, combat state and UI. | Execution flow, component defaults, input setup, death handling and feature completeness. |
| `Blueprint/BPC_AttackSystem` | `Sword Attack`, `Sword Attack Combo`, `Attack index`, `Save Attack?`, `Stop Combo`, `Aiming Bow`, attack/bow input events, damage calls and montage references. | Melee combo system and bow combat. | Combo timing, damage rules, interruption and aim/fire conditions. |
| `Blueprint/BP_Notify_SphereTrace`, `BP_Notify_SwordTraceLoop`, `BP_ShootArrow_Notify`, `BP_Arrow`, `BP_SwordCameraShake` | Assets exist; character/combat assets reference arrow, camera-shake and attack-animation resources. | Animation-driven hit detection, projectile firing and combat feedback. | Exact notify placement, collision filtering and duplicate-hit prevention. |
| `Blueprint/BPC_PlayerStats` | Current/max health and stamina; decrease/increase functions; stamina depletion; level increase and level-up feedback references. | Resource management and character progression. | Regeneration rules, scaling, death behaviour and progression triggers. No XP formula confirmed. |
| Character traversal and stealth | Character symbols include dash, dodge, swimming, vaulting, `Stealth_Back_Assassination`, warp targets and relevant montages. `MotionWarping` is enabled. | Traversal and paired assassination alignment. | Trace rules, state gating, swimming activation, costs and runtime reliability. |
| `Equipment_System/BPC_EquipmentSystem`, `BP_Weapon`, `DB_Weapons`, `E_EquipmentTypes`, `S_Slot`, `S_Weapons` | Equipment/input events, weapon references, slot/weapon data and equipment widget exist. Character contains equip functions for melee, bow, shield and armour. | Pickup, equipment slots, equipping/unequipping and weapon data. | Item persistence, available item types, stat effects and equipment restrictions. |
| `Equipment_System/UI/WB_Equipment`, `WB_EquipableSlot`, `WB_ItemSlot`, `CharacterEquipmentTextureRenderTarget2D` | UI assets and render-target references exist. | Equipment interface with a character preview. | Preview setup and current UI behaviour. |
| `Quest_System/BPC_Quest`, `BP_RequestGiver`, `BPI_QuestGiver`, `S_Quest`, `S_QuestObjective` | Active quest, title/description/objectives/completion fields and quest panel/completion symbols. | Quest giving, objective tracking and completion. | Objective triggers, rewards, branching and structure compatibility. |
| `Quest_System/WB_NPCDialogue`, `WB_QuestGiver`, `WB_QuestHUD`, `WB_QuestObjective`, `WB_QuestSlot`, `WB_Quest_Prompt` | Dialogue and quest UI assets exist. Logs report unknown-structure errors in `WB_QuestGiver` and `WB_QuestSlot`. | Dialogue/quest selection and progress display. | Whether struct errors currently prevent correct loading or execution. |
| `AI/BP_AI_Controller_General`, `BP_AI`, `BP_AI1`, `BP_AI_TreeMonster`, `ABP_AI` | General controller contains sight/hearing perception, target and investigation symbols. | Perception-driven enemy behaviour and enemy variants. | Differences between similarly named assets, inheritance and active map usage. |
| `AI/BT_AI`, `BD_AI`, `Services/BT_Service_GetDistanceToTarget`, `Tasks/BT_Task_AttackTarget`, `BT_Task_ChaseTarget`, `BT_Task_ClearInvestigation`, `BT_Task_PatrolRandomPoint` | Behaviour tree references patrol, chase, attack and investigation tasks; blackboard contains target/investigation keys. | Patrol, detection, investigation and combat decision-making. | Branch conditions, perception tuning and task completion rules. |
| `AI/Boss/BP_AI_Boss`, `BP_AI_Controller_Boss`, `BT_AI_Boss`, `BD_AI_Boss` | Separate boss assets exist. | Specialised boss behaviour. | Actual differences and encounter completeness. |
| `AI/Civilian/BP_AI_Civilian`, `BP_AI_Civilian1`, `BP_AI_Controller_Civilian`, `BT_AI_Civilian`, `BD_AI_Civilian` | Separate civilian assets exist. | Civilian behaviour. | Differences, interaction capability and runtime use. |
| `Blueprint/Animals/BP_Animal`, `BP_Elephant`, `BP_Hippo`, `BP_Mount_Zebra`, `BPI_Mount` | Animal assets; zebra mount references riding animation, movement/look/interact inputs, player character and mapping context. | Animal behaviour and zebra mounting/riding. | Possession, dismounting and state restoration. |
| `Chest/BP_Chest`, `BPI_Chest` | Chest implements interface; `ChestOpened?`, `Open Chest`/`OpenChest`, opening animation and quest-component references. | Interactable chest with possible quest progression. | Loot/rewards and exact quest update logic. |
| `Blueprint/BP_Area`, `BP_Dummy`, `BP_Dummy_Child`, `BP_ThrowableModel`, `BPI_Assassination` | Assets exist; player references throwable and assassination interface. | Area triggers, combat test targets, throwable interaction and assassination contract. | `BP_Area` purpose and exact gameplay effects need graph inspection. |
| `ThirdPerson/Blueprints/BP_ThirdPersonGameMode`, `Blueprint/BP_SaveGame` | Save/load calls, `save1` slot string, health/level/max-stamina and quest-related fields; equipment slot struct reference. `Saved/SaveGames/save1.sav` exists. | Player progression persistence. | Complete saved-field list, load order, error handling and whether any actor/world state is persisted. No evidence of a complete world backup in the save. |
| `UI/WB_HUD`, `WB_PauseMenu`, `WB_MainMenu`, `WB_Boss_HealthBar`, `WB_BowCrossHair`, `WB_Assissinate_Prompt`; `Blueprint/GM_MainMenu`, `GS_GameState` | Assets exist; player references HUD/pause UI. | HUD, menus and gameplay feedback. | Menu flow and actual GameState use. Preserve original spelling `WB_Assissinate_Prompt`. |

## Input mappings and player controls

Source: decoded serialized action references and key properties in `Content/ThirdPerson/Input/IMC_Default.uasset`. Action assets are under `Content/ThirdPerson/Input/Actions/`.

These mappings are confirmed asset data. Runtime results still depend on active mapping contexts, modifiers, triggers, event types, state checks and input consumption.

| Input action | Mapped controls |
|---|---|
| `IA_Move` | W, A, S, D; arrow keys; `Gamepad_Left2D` |
| `IA_Look` | `Mouse2D`; `Gamepad_Right2D` |
| `IA_Jump` | SpaceBar; `Gamepad_FaceButton_Bottom`; Touch1 |
| `IA_Crouch` | LeftControl; an additional entry uses `None` |
| `IA_Vault` | LeftShift |
| `IA_Dash` | F |
| `IA_Dodge` | X |
| `IA_Interact` | E |
| `IA_EquipmentMenu` | B |
| `IA_TargetLock` | R |
| `IA_ThrowObject` | V |
| `IA_PauseMenu` | Delete |
| `IA_Attack` | LeftMouseButton |
| `IA_Assassination` | RightMouseButton |
| `IA_Blocking` | RightMouseButton |
| `IA_BowShoot` | RightMouseButton |

Important unresolved details:

- Right mouse is shared by assassination, blocking and bow shooting. Inspect triggers and state gating before describing the player-facing behaviour.
- Shift maps to vault; no explicitly named sprint action was established.
- Gamepad mapping in this context covers movement, camera and jump; equivalent mappings for the other actions were not found here.
- Movement direction/sign and axis swizzling were not fully reconstructed.
- Some input events live in components: attack/bow in `BPC_AttackSystem`, equipment/interact in `BPC_EquipmentSystem`, movement/look/interact references in the mount.

## Lost map: Desert.umap

### Identity and surviving data

**Developer-confirmed identity:** `Content/Levels/Desert.umap` is the lost open-world map.

Confirmed filesystem and serialized evidence:

- File size: **38,763,190 bytes** (about 38.8 MB decimal).
- Contains `++UE5+Release-5.4` engine markers.
- Contains landscape components, heightfield collision components, landscape material instances and a Level Blueprint (`Desert_C` / `ExecuteUbergraph_Desert`).
- References `AI/BP_AI`, `AI/Civilian/BP_AI_Civilian`, `Blueprint/Animals/BP_Animal`, `BP_Elephant`, `BP_Mount_Zebra`, `Chest/BP_Chest`, `Quest_System/BP_RequestGiver`, `ThirdPerson/Blueprints/BP_ThirdPersonGameMode` and `BP_WaterBodyLake`.
- Contains Arabian-building references, desert ambience, ElfArden assets, Water and Landmass resources.

**Inference:** substantial environment and gameplay placement data survives. File size and symbols do not establish completeness, final revision, successful deserialization or visual fidelity.

### Loading failure

`Saved/Logs/SaveMyRPG_2.log` (2025) and `Saved/Logs/SaveMyRPG.log` (current session) report:

> uses an unknown custom version and cannot be loaded for the AssetRegistry

The affected package is `Content/Levels/Desert.umap`. Both logs identify UE 5.4.4. This provides a plausible explanation for a map existing on disk while appearing missing from the Content Browser.

Follow-up inspection identified a Water custom-version GUID in both affected packages, matching the installed UE 5.4 Water source and supported version exactly. See the diagnostic follow-up below. The embedded UE 5.4 markers do not establish a newer-engine mismatch. Complete integrity and loadability remain unverified.

## Autosaves, external actors and other recovery traces

| Source | Confirmed finding | Interpretation / limit |
|---|---|---|
| `Content/__ExternalActors__/ThirdPerson/Maps/ThirdPersonMap/` | 60 actor files, totalling 305,453 bytes at inspection. | All observed external actor folders belong to `ThirdPersonMap`; no separate Desert external-actor tree was found. |
| `Content/__ExternalObjects__/ThirdPerson/Maps/ThirdPersonMap/` | Six external object files, totalling 12,064 bytes. | Preserve alongside the associated map/actors in any future approved recovery copy. |
| `Content/ThirdPerson/Maps/ThirdPersonMap.umap` | 22,259 bytes; external-actor and World Partition symbols. | Small main-level size does not imply an empty level. |
| `Saved/Autosaves/Game/` | 18 `.uasset` files: eight Blueprint/animation autosaves and ten external-actor autosaves. | No `.umap` autosave found. Filesystem dates span June 2025, consistent with the corrected development year; their exact relationship to the loss remains unproven. |
| `Saved/Backup` | No backup files found. | No straightforward whole-map backup restore identified. |
| `Saved/Autosaves/PackageRestoreData.json` | `RestoreEnabled: false`; empty `Packages` list. | Empty manifest does not negate the autosave files on disk. |
| `Saved/Logs/WorldPartition/` | Streaming logs for `ThirdPersonMap`, mainly June 2025 plus current-session logs. | Actor classes, labels, bounds and placement clues survive. Sampled current logs show playground geometry/gameplay actors and no landscape descriptions. Not a full map backup. |
| `Saved/SaveGames/save1.sav` | 2,531-byte save file exists. | No evidence it contains the lost world geometry. |

### External actor autosaves

These reside below `Saved/Autosaves/Game/__ExternalActors__/ThirdPerson/Maps/ThirdPersonMap/`. Nine lack a current actor file at the same hashed relative path after removing `_AutoN`. Missing counterparts do not prove accidental loss; intentional deletion is also possible.

| Autosave filename stem | Matching current actor path? | Observed class references |
|---|---|---|
| `9LTPBFML5T7X7U4PO7AQOZ_Auto2` | Yes; bytes differ | Class not established in this pass |
| `KCLMSD4TNFAZ0YNCGAU6KH_Auto2` | No | `BP_Elephant`, animal base |
| `VXB6OXM0JJ14ITGAS6FWS1_Auto2` | No | `BP_Hippo`, animal base |
| `7ES8550FBHWRYO72SI00NZ_Auto3` | No | `BP_AI`, `BPC_PlayerStats` |
| `OQ2514FV3ECL5H49HF4GAJ_Auto3` | No | `BP_AI`, `BPC_PlayerStats` |
| `IQMCJ4E3FTBD7A6JLFETQO_Auto3` | No | `BP_AI1`, `BPC_PlayerStats` |
| `TISMOC8QPYN5LUY97N3COL_Auto2` | No | `Blueprint/Animals/BP_Animal` |
| `HOXY73O24C5IJ1CRM5E585_Auto3` | No | `BP_Elephant`, animal base |
| `NUX39N3U4TVS7W480PVQ58_Auto2` | No | `BP_Mount_Zebra` |
| `1OT49PWAVIN10HLEVLF9C0_Auto3` | No | `BP_AI_Civilian`, enemy base/stats |

Other autosaves include `BP_Dummy_Auto1`, `BP_RequestGiver_Auto2`, two `BP_ThirdPersonCharacter` versions and four `ABP_RPGCharacter` versions. Their graph differences were not analysed.

### Other maps worth inspecting

- `Content/Dungeon_Modular_V1/Maps/DUN_DungeonExample_MAP.umap` — 3,059,402 bytes; local `ReadME.txt` points to this map folder. Its actual role and amount of custom work remain unresolved.
- `Content/Maps/Hidden_Shrine_Day.umap` — 4,314,760 bytes; contains civilian and gameplay GameMode references, suggesting a gameplay-adapted copy.
- `Content/Hidden_Shrine/Maps/Hidden_Shrine_Day.umap` — separate 4,545,717-byte map alongside evening/night/overview variants.
- `Content/Maps/Default.umap`, `Content/ThirdPerson/Maps/MainMenu.umap` and multiple vendor/template demonstration maps also survive.

No complete Asset Registry referencer/reachability audit was performed. Environment assets that appear unused cannot yet be classified as orphaned remnants of Desert.

## Version history, sibling project and archive

### Local Git

- `509465e` — initial commit, March 19, 2026.
- `22b9f33` — `re-upload`, March 19, 2026; adds `ReadME.txt`.
- Maps, including Desert, already exist in the initial commit.
- Local reflogs show no earlier development history. `git fsck --full --no-reflogs --unreachable` reported no unreachable objects.
- Content uses Git LFS rules. Remote history and remote LFS availability were not investigated or fetched.
- Pre-existing working-tree state: modified `.gitattributes`; untracked `FEATURE_INVENTORY.txt`. These were not changed by the investigation.

**Assessment:** available local Git history does not provide a 2025 pre-loss revision.

### Sibling project: `F:\UE5_project\RPG`

Same map set; no autosave files or backup files found there. A byte-hash comparison of 27 maps plus 60 external actors (87 files) found two differences:

1. `Content/Dungeon_Modular_V1/Maps/DUN_DungeonExample_MAP.umap`
2. `Content/__ExternalActors__/ThirdPerson/Maps/ThirdPersonMap/0/AT/9LTPBFML5T7X7U4PO7AQOZ.uasset`

The sibling Desert map is byte-identical. The two differing assets may preserve useful variants, but their semantic differences were not inspected. External object contents and the entire sibling project were not exhaustively compared.

### Archive: `F:\UE5_project\源代码.zip`

- Archive inventory contains 3,490 entries.
- All 97 map/external-actor files in the archive match current copies by CRC. This is a metadata/content comparison, not a cryptographic identity guarantee.
- Saved files include 18 `.uasset` autosaves, logs, config, a savegame and screenshot; no additional `.umap` backup was found.
- A full comparison of archive Saved files against local files stopped on permission denial for `Saved/Telemetry/Telemetry.json`. No archive extraction or restoration occurred.

## Recovery options and feasibility

| Option | Feasibility and evidence | Required next evidence |
|---|---|---|
| Diagnose and load Desert in an approved isolated copy | **Highest priority; promising, unverified.** Developer identifies it as the lost map; substantial landscape/gameplay data survives. | Water GUID identified; verify actual registration/loading in an approved copy, then dependencies, package integrity and level contents. |
| Inspect surviving dungeon/shrine environments | **Good** for finding usable portfolio environments; uncertain historical relationship to the loss. | Level contents, Level Blueprints and comparison with vendor originals. |
| Recover external-actor autosave variants | **Moderate** for individual placements; **low** for a complete lost-world recovery. | Map ownership, actor GUIDs/transforms, dependency loading and comparison against current actors. |
| Compare sibling project's two differing assets | **Good** for investigating those variants. | Editor-level semantic comparison in an approved copy. |
| Recover through available local Git | **Low** for the 2025 loss. | Older repository/remotes/backups not present in observed local history. |
| Reconstruct placements from logs | **Limited** partial reconstruction. | Extract actor metadata and locate corresponding assets; logs do not contain complete world data. |
| Search other drives, archives, cloud/versioned backups | **Unknown; not exhaustively investigated.** | Original storage locations and historical copies. |

No restore, copy, move, deletion, plugin/config change, asset conversion or package-header editing is authorised by this inventory. Future recovery mutations require developer approval. Editing custom-version header values is not an established recovery solution.

## Recommended Blueprint inspection and exports

For graph analysis, export whole relevant node selections as Blueprint clipboard text, including connected nodes and comments. Export each called function/macro separately where needed. Supply variable types/defaults, component settings, inheritance and interface details alongside graph text. Screenshots help with layout but should include readable pin connections.

1. **`BP_ThirdPersonCharacter`:** BeginPlay and input-context setup; input handlers; `Interact`; target lock; damage/death; dash/dodge; swimming; vault traces/warp targets; assassination; save/load calls.
2. **`IMC_Default` and all action assets:** full mappings, modifiers, triggers and value types. Prioritise right-mouse overlap and crouch's `None` entry.
3. **`BPC_AttackSystem`:** attack input, combo continuation/reset, bow aim/fire and damage. Include trace/arrow notifies and montage notify timing.
4. **`BP_ThirdPersonGameMode` / `BP_SaveGame`:** `Save Game`, `Load Game`, `Load Player Parameters`, slot defaults, saved variables and schema.
5. **`BPC_PlayerStats`:** health/stamina functions, regeneration/depletion, level progression and death outputs.
6. **Quest assets:** `BPC_Quest`, `BP_RequestGiver`, `WB_QuestGiver`, `WB_QuestSlot`, `S_Quest`, `S_QuestObjective`; inspect unknown-structure errors, objective updates and rewards.
7. **Equipment assets:** pickup, equip/unequip, slot updates, `DB_Weapons` rows, equipment widget and preview setup.
8. **AI:** general perception graph, `BT_AI`, `BD_AI`, tasks/services; then boss/civilian differences and animation integration.
9. **`BP_Mount_Zebra`:** mount interaction, possession, input context and dismount/state restoration.
10. **Level Blueprints:** `ThirdPersonMap`, dungeon and customised shrine; **Desert after its loading issue is understood**. Inspect level-specific progression, sequences and transitions.

## Portfolio and resume guidance

Currently supportable project description, with attribution to the developer's account:

> Developed a primarily Blueprint-based Unreal Engine 5.4 RPG project in 2025, with implementation evidence for melee combos, bow combat, health/stamina and levelling, equipment, quests, perception-driven AI, traversal and mounting.

Before using stronger wording such as “completed,” “shipped,” “production-ready,” or “fully recovered,” verify runtime behaviour. Establish personal authorship/customisation versus marketplace/template content. Do not claim performance improvements, scale, player counts or quantified results without measurements.

Useful future evidence: short gameplay captures, readable graphs demonstrating design decisions, a verified feature checklist, known limitations, authored-versus-imported asset attribution, and an accurate Desert recovery outcome.

## Technical references consulted

- [Epic: One File Per Actor](https://dev.epicgames.com/documentation/de-de/unreal-engine/one-file-per-actor-in-unreal-engine) — actor instances can be stored separately from the main map; external files matter for recovery.
- [Epic: Versioning of Assets and Packages](https://dev.epicgames.com/documentation/en-us/unreal-engine/versioning-of-assets-and-packages-in-unreal-engine) — package/version incompatibilities can prevent assets appearing in the Content Browser. This is general context, not proof of Desert's specific cause.

The investigation's project-specific findings come from local evidence, not these general documentation pages.


## Diagnostic follow-up: C++ startup failure and Water dependency

### Corrected chronology

The developer corrected the development year to **2025**, replacing the earlier recollection of 2024. They recall adding C++, being unable to reopen the original project, and subsequently creating or repairing a SaveMyRPG copy in which Desert appeared missing. This recollection is consistent with the observed June 2025 logs, but the exact copying/recovery steps remain unknown.

### Original RPG startup failure — confirmed cause in retained logs

`F:/UE5_project/RPG/RPG.uproject` declares a runtime C++ module named `RPG`. Retained `RPG` logs show:

- `Incompatible or missing module: RPG`.
- UnrealBuildTool attempts to build the Editor target.
- `No Visual C++ installation was found. Please download and install Visual Studio 2022 with C++ components.`
- `Visual Studio 2022 x64 must be installed in order to build this target.`
- `Still incompatible or missing module: RPG`, followed by engine exit.

This confirms that the retained startup attempt could not build the missing/incompatible module because the required C++ toolchain was unavailable. It does not establish whether Visual Studio is installed today or explain every earlier startup failure. Current `SaveMyRPG.uproject` has no `Modules` declaration.

### Desert custom-version failure — Water identified

Read-only parsing of package custom-version tables found:

| Package | Water GUID | Saved version |
|---|---|---|
| `Content/Levels/Desert.umap` | `40D2FBA7-4B484CE5-B0385A75-884E499E` (four UE FGuid words) | 7 |
| `Content/ThirdPerson/Blueprints/BP_WaterBodyLake.uasset` | Same | 7 |

Installed source `F:/UE5/UE_5.4/Engine/Plugins/Experimental/Water/Source/Runtime/Private/WaterVersion.cpp` declares the exact GUID as `FWaterCustomVersion::GUID` and registers it using `FCustomVersionRegistration`, with friendly name `Water`. `Runtime/Public/WaterVersion.h` defines `LatestVersion` as 7. Thus these packages' Water custom-version values match the installed engine plugin; this is not evidence of a newer Water format.

Configuration and loading evidence:

- Original `RPG.uproject` explicitly enables both `Water` and `Landmass`.
- Current `SaveMyRPG.uproject` explicitly enables neither.
- Installed `Water.uplugin` has `EnabledByDefault: false` and declares Landmass as an enabled dependency.
- Existing current-session startup log has no `Mounting ... Water` or `Mounting ... Landmass` entries; both affected packages report the unknown-custom-version error.
- Installed `UnrealEditor-Water.dll` and `UnrealEditor-WaterEditor.dll` exist; the plugin is available on disk.
- Installed Asset Registry source contains the exact observed error in its custom-version validation path (`Engine/Source/Runtime/AssetRegistry/Private/AssetDataGatherer.cpp`, around line 4332).

**Strongly supported diagnosis:** Water is not loaded/registered in the observed SaveMyRPG session, leaving these packages' Water custom version unknown. Loss of the original project's explicit plugin configuration is the leading explanation. The log does not print the offending GUID; this conclusion combines package headers, matching plugin registration source, project configuration and loading logs rather than a runtime GUID trace.

**Still unresolved:** whether enabling dependencies is sufficient to load Desert completely; additional missing references, struct issues or damage could appear afterwards. This was the pre-test status; the approved isolated-copy validation below subsequently loaded Desert successfully.

### Proposed verification (subsequently approved and executed below)

Use an isolated copy with UE 5.4.4, retain all original files, explicitly enable the original Water/Landmass dependencies in that copy, and check whether the custom-version errors disappear and Desert becomes visible/loadable. Do not add the missing RPG C++ module merely to test Desert: its necessity for the map has not been established. Loading may write logs/cache and saving may change assets, so this verification is separate from the completed read-only diagnosis.


## Approved isolated-copy validation — December 8, 2026

**Result: Desert was recognised by the Asset Registry and successfully loaded in UE 5.4.4 after explicitly enabling Water and Landmass in a test copy.** This verifies the loading remedy; it does not establish full visual or gameplay correctness.

The developer explicitly authorised creating a copy and testing. Test project:

`F:/UE5_project/SaveMyRPG/RecoveryTest/SaveMyRPG_WaterTest/SaveMyRPG.uproject`

Copied the original `Config`, `Content` (2,858 files; about 10.03 GB) and `.uproject`. Changed only the test `.uproject` to add enabled Water/Landmass entries. PythonScriptPlugin was enabled via the command line for inspection. No missing RPG C++ module was added. The copy is nested under `RecoveryTest` because that directory is within the authorised writable workspace; it is not original project Content.

Used `UnrealEditor-Cmd.exe` with a Python commandlet, `-nullrhi`, unattended mode and no audio. The script synchronously scanned the Asset Registry, loaded `/Game/Levels/Desert` and enumerated actors. It did not invoke asset/map save functions. Initial sandboxed launches exited without logs; the approved unrestricted launch ran the actual verification.

Evidence files in the test directory:

- `verify_desert.py` — exact inspection script.
- `verification.log` — engine log.
- `recovery_result.json` — structured results.
- `integrity_check.json` — post-test content/config comparison.

Observed results:

- Water and Landmass mounted successfully.
- Asset Registry lookup valid: **true**.
- World loaded: **true**, path `/Game/Levels/Desert.Desert`.
- **65 Actors** enumerated. Includes **3 Landscape Actors**, a lake, WaterZone, Water/Landmass brush managers, InstancedFoliageActor, **20 Arabian building Blueprint Actors**, 3 enemy AI, 4 civilians, a quest giver, 2 chests, elephant, zebra mount and 4 LevelSequenceActors. Actor count is not a count of meshes, landscape components or foliage instances.
- Verification script completed successfully; the previous unknown-custom-version error did not recur.
- Commandlet process returned **exit code 1** because the overall run logged **8 errors and 11 warnings**, despite successful map loading. This was not a clean test pass for the whole project.

Remaining errors/warnings:

1. Missing water collision profile configuration (`WaterBodyCollision` should be investigated before gameplay validation); no automatic config repair was accepted.
2. Seven unknown-structure errors in `WB_QuestGiver` and `WB_QuestSlot`.
3. Legacy input mapping warnings in `BP_ElfArden` and other logged warnings. These do not negate the successful world load but may affect gameplay.

No rendered screenshot, interactive editor inspection or Play-in-Editor test was performed. Rendering, collision behaviour, quest functionality, final-revision completeness and original visual appearance remain unverified. The test wrote generated logs/cache/intermediate data; it did not save Content assets or restore anything into the original project.

**Updated diagnosis:** the original project's retained C++ startup failure is explained by the unavailable Visual C++ toolchain; the surviving Desert map's Asset Registry/loading blocker is resolved in the isolated copy by restoring Water/Landmass plugin configuration. Whether this exactly reproduces every historical step remains dependent on the developer's recollection.

Post-test integrity verification: SHA-256 comparisons found **zero differences across all 2,858 Content files and all five copied Config files** between the original and test copy. The original `.uproject` still lists only ModelingToolsEditorMode and MotionWarping. Test assets were not resaved; the test `.uproject` is the intentional configuration difference.


## Recovery baseline prepared for version control

The developer subsequently opened the recovery project and explicitly confirmed that the scene was visually restored. This adds manual visual confirmation to the commandlet loading evidence, without establishing full gameplay correctness.

The canonical Git checkout now preserves the existing GitHub portfolio/documentation commits and includes enabled Water/Landmass plugin configuration. Four assets saved during subsequent manual testing were copied from the recovery project: `Levels/Desert.umap`, `StarterContent/Architecture/Floor_400x400.uasset`, `StarterContent/HDRI/HDRI_Epic_Courtyard_Daylight.uasset`, and `StarterContent/Props/SM_Rock.uasset` (all under Content). Their semantic changes have not been independently reviewed. This is the baseline to resume development from; the earlier no-save integrity result refers specifically to the automated validation run before manual testing.

Original development history is retained. Local recovery experiments and pre-cleanup archives are excluded from Git; generated caches/logs are not a substitute for versioned source assets. The developer authorised archiving and removing the neighbouring `F:/UE5_project/RPG` directory, after backup verification and the recovery GitHub push; archive verification evidence is retained under local `RecoveryTest/Archives/`.

Pre-cleanup backup completed: `RecoveryTest/Archives/RPG_before_cleanup.zip`, 3,139 files, 10,888,807,340 bytes, full archive CRC validation passed. A broader comparison also found old-only character resources and additional Blueprint variants beyond the initial map/actor comparison; all are retained in this local archive. The archive is intentionally excluded from GitHub.

Version-control outcome: recovery commit `1fcd384` and annotated tag `recovery/desert-2026-12-08` were pushed to the existing GitHub repository with all four changed LFS objects (111 MB). Previous history was preserved. After archive/source-path checks, the developer-selected old `F:/UE5_project/RPG` directory was removed; the verified local ZIP remains. Continue development from `F:/UE5_project/SaveMyRPG/SaveMyRPG.uproject`; the test copy remains ignored.
