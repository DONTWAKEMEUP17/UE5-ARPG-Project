# RPG game demo

A Blueprint-driven third-person action RPG prototype built in Unreal Engine
5.4. The project combines melee and ranged combat, stealth actions, AI,
equipment, quests, save data, UI, cinematics, and level exploration in a
single playable graduation-project prototype.

Developed by **Xiaoyu Zhong** ([DONTWAKEMEUP17](https://github.com/DONTWAKEMEUP17))
as an undergraduate graduation project.

## Project snapshot

| | |
| --- | --- |
| Engine | Unreal Engine 5.4 |
| Implementation | Blueprint gameplay; minimal C++ startup module |
| Rendering target | Desktop, DirectX 12 / Shader Model 6 |
| Source control | Git with Git LFS for Unreal content |
| Main project | `SaveMyRPG.uproject` |
| Default map | `Content/ThirdPerson/Maps/ThirdPersonMap.umap` |

## Recovered Desert map

Development year: **2025**. `Content/Levels/Desert.umap` survives and loads in
UE 5.4.4 with the **Water** and **Landmass** plugins enabled in the project.
The restored configuration is included in `SaveMyRPG.uproject`; no project C++
module is required. The developer also confirmed the scene opens visually.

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
changes in text and a progress bar. Existing player Blueprints are not migrated.
See the [stats component guide](docs/RPG_STATS_COMPONENT.md) for rules, automated
checks, manual verification and remaining integration work.

## Portfolio focus

The project is presented for its Blueprint gameplay architecture and systems
integration—not as a claim of authorship over Marketplace/Fab art packs. The
strongest areas for a technical review are the combat component, Enhanced Input
setup, AI behavior trees, equipment and quest systems, animation integration,
UMG interface, save data, and assembled gameplay flow.

## Gameplay systems

The repository contains the following project-specific systems and integration
work:

- **Combat:** sword combo flow, hit traces, blocking, dodging, camera shake,
  damage feedback, bow aiming/shooting, and throwable objects.
- **Traversal and stealth:** crouching, dash, vaulting, target lock, and paired
  assassination animations.
- **AI:** blackboards and behavior trees for general enemies, bosses, and
  civilians, with patrol, investigation, chase, distance checks, and attacks.
- **Character progression:** player-stat component, equipment slots, weapon
  data, equipment UI, and save-game data.
- **Quests and interaction:** quest giver interface, objectives, dialogue,
  prompts, quest HUD, chests, and interactable actors.
- **Presentation:** main and pause menus, HUD, boss health bar, bow crosshair,
  investigation indicators, audio systems, and an opening cinematic.
- **World:** dungeon, desert, and shrine environments assembled from
  third-party asset packs.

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
├── docs/                      Architecture, attribution, and media guidance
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

No representative gameplay images or video are currently checked into the
repository. The [media capture guide](docs/media/README.md) defines the exact
shots and demo sequence needed for a strong portfolio presentation without
misrepresenting concept art as gameplay.

## Asset attribution and licensing

This repository contains original Blueprint integration work together with
third-party content. Those assets remain subject to their respective licenses
and are **not** relicensed by this repository. See
[Third-party assets](docs/THIRD_PARTY_ASSETS.md) for the current inventory and
the license records still needed before redistributing a packaged build.

No general open-source license is granted for the repository's art, audio,
animations, or other third-party content.

## Development status

This is an archived prototype rather than a production release. The repository
structure and text configuration have been reviewed, but gameplay and packaging
must be validated from a full Git LFS checkout in Unreal Engine 5.4.
