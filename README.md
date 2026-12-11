# Save My RPG

A Blueprint-first third-person RPG prototype built in Unreal Engine
5.4. The project combines melee and ranged combat, stealth actions, AI,
equipment, quests, save data, UI, cinematics, and level exploration in a
single playable graduation-project prototype.

Developed by **Xiaoyu Zhong** ([DONTWAKEMEUP17](https://github.com/DONTWAKEMEUP17))
as an undergraduate graduation project.

**[Watch the gameplay demo on YouTube (1:41)](https://youtu.be/ZbrUgw7z-nw)**

## Project snapshot

| | |
| --- | --- |
| Engine | Unreal Engine 5.4 |
| Implementation | Blueprint gameplay + tested C++ attributes/persistence; player integration in progress |
| Rendering target | Desktop, DirectX 12 / Shader Model 6 |
| Source control | Git with Git LFS for Unreal content |
| Main project | `SaveMyRPG.uproject` |
| Default map | `Content/ThirdPerson/Maps/ThirdPersonMap.umap` |

## Recovered Desert map

Development year: **2025**. `Content/Levels/Desert.umap` survives and loads in
UE 5.4.4 with the **Water** and **Landmass** plugins enabled in the project.
The restored plugin configuration is included in `SaveMyRPG.uproject`. The
project now also contains a C++ module; build it before opening a fresh checkout.
The developer confirmed that the recovered scene opens visually.

Open `SaveMyRPG.uproject`, then open `Content/Levels/Desert` in the Content
Browser. The default startup map remains `ThirdPersonMap`. Use **Selected
Viewport** Play mode to control the player; Simulate mode does not automatically
possess the player character.

Known follow-up issues: Water collision-profile configuration and quest-widget
unknown-structure errors. Successful map loading is not a complete gameplay test.
See [Project investigation](docs/PROJECT_INVENTORY.md) for evidence and limits.
Local `RecoveryTest/` copies, archives and generated files are excluded from Git.

## Standalone C++ stats test

The `codex/player-stats-cpp` development branch includes a standalone attributes
component and an isolated Blueprint/UMG test. After building the Editor target,
open `Content/Tests/L_StatsTest`, run Selected Viewport Play, and click the game
viewport. **H** removes 25 health; **J** restores 25. The test displays health
changes in text and a progress bar. **K** saves attributes to the separate
`RPGStats_Cpp` slot; **L** restores them and refreshes the UI. This isolated
workflow was manually verified. Player health/HUD integration has started;
full player migration and legacy-save integration are not complete.
See the [stats component guide](docs/RPG_STATS_COMPONENT.md) for rules, automated
checks, manual verification and remaining integration work.

## Portfolio focus

The project is presented for its Blueprint gameplay architecture and systems
integration—not as a claim of authorship over Marketplace/Fab art packs. The
strongest areas for a technical review are the combat component, Enhanced Input
setup, AI behavior trees, equipment and quest systems, animation integration,
UMG interface, save data, and assembled gameplay flow.

## Gameplay systems and implementation status

**Status key:** C++ core validated = implemented and checked independently;
player integration in progress = selected player connections are being migrated;
Blueprint implementation = legacy gameplay remains Blueprint-driven. Asset or
graph evidence alone does not mean every feature passed a current runtime test.

| System | Important assets / confirmed evidence | Implementation and validation | Remaining work / uncertainty |
| --- | --- | --- | --- |
| Player character | `BP_ThirdPersonCharacter` coordinates input, components, interactions and damage. | **Blueprint + partial C++ integration.** Player damage is wired to `CppStats`; health notifications update the existing HUD. Manual damage/HUD checks reported. | Finish treatment/max-health paths, stamina, XP, legacy save callers and complete death/gameplay regression. |
| Melee and ranged combat | `BPC_AttackSystem`: combo index/buffering, attack montages, sword traces, bow aiming; trace/arrow notifies and `BP_Arrow`. | **Blueprint implementation.** Graph exports reviewed; combo, bow, shield and boss clips included in the reel. | No C++ combat migration. Recheck attack interruption, timing, collision and per-swing hit rules. |
| C++ health, stamina and progression | `URPGStatsComponent`: resource changes, delegates, XP carry-over, multi-level advancement. | **C++ core validated.** Health/stamina start at 100/100; XP 0/100; each level threshold increases by 150. Automated checks and Blueprint/UMG test scene pass. | Player health integration is partial; full stamina/XP/HUD migration remains. Initial level 1 is provisional. |
| C++ attribute persistence | `FRPGStatsSnapshot`, `URPGStatsSaveGame`, `URPGStatsSaveLibrary`. | **C++ core validated.** Snapshot validation, atomic rejection, disk save/load, separate-slot protection; manual K/L restoration refreshes the test health bar. | Attributes only: no equipment, quests or world state. Original GameMode save flow is not migrated; no automatic legacy-save conversion. |
| Legacy player stats | `BPC_PlayerStats`: health/stamina/XP functions and direct widget updates. | **Blueprint retained during migration.** `UseCppHealthUI` opt-out added to prevent legacy player-health UI overwriting native values; AI/Dummy paths retained. | Audit remaining health writes and callers; keep component until dependent systems are migrated. |
| Traversal and stealth | Player dodge/dash/swimming/vault symbols; paired assassination montages and Motion Warping targets. | **Blueprint implementation.** Vaulting/assassination and movement shown in recorded footage. | Swimming and all state transitions have not received a full current regression pass. |
| Equipment | `BPC_EquipmentSystem`, `BP_Weapon`, `DB_Weapons`, slot/weapon structs and UMG equipment widgets. | **Blueprint implementation.** Equipment UI, item selection and character preview shown in footage. | Native attribute integration and equipment effects require verification; no C++ equipment rewrite. |
| Quests and dialogue | `BPC_Quest`, `BP_RequestGiver`, `BPI_QuestGiver`, `S_Quest`, `S_QuestObjective` and quest widgets. | **Blueprint implementation.** Quest/chest feedback is visible in recorded footage; assets and exported references survive. | Current logs report unknown-structure errors in quest widgets. Full quest correctness is not established. |
| Enemy AI | General AI controller has sight/hearing perception; `BT_AI`/`BD_AI` and patrol/chase/investigation/attack tasks; boss/civilian variants. | **Blueprint implementation.** Perception/pursuit and boss sequences shown in footage; controller/task references reviewed. | Boss/civilian differences and complete behaviour regression remain; no C++ AI migration. |
| Animals and mounts | Animal Blueprints, `BP_Mount_Zebra`, `BPI_Mount`, riding animation and movement/input references. | **Blueprint/content integration.** Animal actors shown in the gameplay test environment. | Mounting is supported by asset/graph evidence; full riding/dismounting behaviour was not newly validated or shown in this reel. |
| Chests and interactions | `BP_Chest` implements `BPI_Chest`, tracks opening and references the quest component. | **Blueprint implementation.** Recorded chest/objective feedback included. | Verify rewards, repeat interactions and current quest-struct compatibility. |
| Legacy saving and menus | `BP_ThirdPersonGameMode`, `BP_SaveGame`, `GM_MainMenu`, HUD/menu widgets; existing `save1.sav`. | **Blueprint implementation retained.** Legacy save contains player/quest/equipment-related fields; native stats saves use a separate format/slot. | No evidence of complete world persistence. Original menus and full legacy save/load flow need regression and native-property integration. |
| World and day-night cycle | `Desert.umap`, `DUN_DungeonExample_MAP`, shrine maps; Desert Level Blueprint with `Day Night Cycle Speed` and light-rotation references. | **Level assembly + Blueprint.** Desert recovered by restoring Water/Landmass configuration; recorded dusk-to-night transition shown in the reel. | Imported environment art is third-party. Remaining lighting, water collision and packaging checks are separate work. |

Independent C++ checks cover 16 test groups, including resource/event behaviour,
XP boundaries, reference-model comparisons, snapshots and local persistence.
The test script passes, while the engine command still reports the known Water
collision-profile issue. This is not a claim of a zero-error whole-project build
or a completed player-system migration.

## Architecture

```mermaid
flowchart LR
    Input["Enhanced Input"] --> Player["Player Character"]
    Player --> Combat["Attack System"]
    Player --> Equipment["Equipment System"]
    Player --> Quest["Quest System"]
    Player --> Save["Save Game"]
    Combat --> Animation["Montages + Trace Notifies"]
    AI["AI Controllers"] --> BT["Blackboards + Behavior Trees"]
    BT --> Tasks["Patrol / Investigate / Chase / Attack"]
    UI["UMG Interface"] --> Stats["Player Stats"]
    UI --> Equipment
    UI --> Quest
    World["Maps + Interactables"] --> Player
    World --> AI
```

See [Architecture](docs/ARCHITECTURE.md) for the component inventory,
responsibilities, and safe organization guidance.

## Repository structure

```text
.
├── Config/                    Project and platform settings
├── Content/
│   ├── AI/                    Controllers, blackboards, behavior trees
│   ├── Blueprint/             Shared gameplay components and actors
│   ├── Characters/            Player character and animation integration
│   ├── Cinematics/            Opening level sequences
│   ├── Equipment_System/      Weapons, slots, data, and equipment UI
│   ├── Quest_System/          Quest data, objectives, dialogue, and UI
│   ├── ThirdPerson/           Character, game mode, input, and primary maps
│   ├── UI/                    HUD, menus, prompts, and indicators
│   └── ...                    Licensed environment/character asset packs
├── Source/SaveMyRPG/           C++ module, attributes, snapshots, persistence
├── Tests/                     UE Python component/persistence checks
├── docs/                      Architecture, status, attribution, and media
└── SaveMyRPG.uproject
```

Unreal assets are binary and reference one another by package path. Do not move
`Content/` folders in Finder or a shell. Reorganize them inside Unreal Editor,
then run **Fix Up Redirectors in Folder** and verify every affected map.

## Run locally

### Prerequisites

- Unreal Engine 5.4 (validated with 5.4.4)
- Windows C++ toolchain: VS 2022 Build Tools, MSVC 14.38, Windows SDK 22621, .NET Framework 4.8 SDK
- Git
- [Git LFS](https://git-lfs.com/)
- A machine capable of running the UE5 desktop renderer

### Setup

```bash
git lfs install
git clone https://github.com/DONTWAKEMEUP17/UE5-ARPG-Project.git
cd UE5-ARPG-Project
git lfs pull
```

Build `SaveMyRPGEditor Win64 Development` with UE 5.4 Build.bat before opening
`SaveMyRPG.uproject` on a fresh checkout; compiled binaries are not versioned.
Allow the editor to compile shaders. The default level remains
`ThirdPerson/Maps/ThirdPersonMap`. See [C++ module guide](docs/CPP_MODULE.md)
for file responsibilities, the build command, and validation limits.

Input is implemented with Enhanced Input. The mapping context and individual
actions are under `Content/ThirdPerson/Input/`; bindings are best reviewed in
Unreal Editor because they are stored in binary assets.

## Media

[![Save My RPG gameplay demo](docs/media/demo-preview.jpg)](https://youtu.be/ZbrUgw7z-nw)

**[Watch on YouTube (101 seconds)](https://youtu.be/ZbrUgw7z-nw)** · [Download the 1080p video](docs/media/SaveMyRPG_RPG_Demo_101s.mp4)

Gameplay footage is primarily Blueprint-driven. The ending system card identifies
validated native attributes/persistence and marks full player integration as in
progress; the reel does not contain the new standalone C++ test-scene recording.
It includes the revised Animals source range (3-12 seconds) and the recovered
Desert dusk-to-night sequence. Original audio is retained and has not been
manually auditioned end-to-end. Some debug traces remain in the source footage.

Videos use Git LFS. See the [system card](docs/media/systems-overview.png),
[edit decision list](docs/media/demo-edit-plan.json), and
[media notes](docs/media/README.md). Original recordings, intermediate renders,
older cuts and local archives are not uploaded. The existing repository URL is
retained for compatibility; the project display name and genre are **RPG**.

## Asset attribution and licensing

This repository contains original Blueprint integration work together with
third-party content. Those assets remain subject to their respective licenses
and are **not** relicensed by this repository. See
[Third-party assets](docs/THIRD_PARTY_ASSETS.md) for the current inventory and
the license records still needed before redistributing a packaged build.

No general open-source license is granted for the repository's art, audio,
animations, or other third-party content.

## Development status

The 2025 Blueprint prototype is being revisited for a portfolio. This branch adds
validated C++ attributes and independent persistence, with player health/HUD
connections now partly migrated. Treatment, stamina, XP, formal save integration,
combat migration and packaged-build regression are still pending. Original
Blueprint systems remain in use. Water collision configuration and quest-widget
structure errors remain known issues.

This checkpoint preserves working source, manually saved integration assets and
the portfolio reel; it is not a production release or a claim of full C++ conversion.
