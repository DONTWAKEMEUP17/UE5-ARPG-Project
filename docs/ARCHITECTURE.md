# Architecture

For the current C++/Blueprint migration and validation status, see the
[system status table](../README.md#gameplay-systems-and-implementation-status).
The Blueprint inventory below describes the legacy architecture.

Save My RPG is a Blueprint-first Unreal Engine 5.4 project. The architecture
below is reconstructed from the project's asset inventory. Binary Blueprint
connections and runtime behavior should be confirmed in Unreal Editor before
making deeper gameplay changes.

## System overview

```mermaid
flowchart TB
    subgraph Player["Player layer"]
        Input["Enhanced Input mapping"]
        Character["BP_ThirdPersonCharacter"]
        Stats["BPC_PlayerStats"]
        Attack["BPC_AttackSystem"]
        Save["BP_SaveGame"]
    end

    subgraph Gameplay["Gameplay systems"]
        Equipment["BPC_EquipmentSystem"]
        Quests["BPC_Quest"]
        Interaction["Chests / quest givers / throwable actors"]
        Weapons["Sword / bow / shield / arrow"]
    end

    subgraph AI["AI layer"]
        Controllers["Enemy / boss / civilian controllers"]
        Trees["Behavior trees + blackboards"]
        Behaviors["Patrol / investigate / chase / attack"]
    end

    subgraph Presentation["Presentation layer"]
        Animation["Animation Blueprint + montages + notifies"]
        UI["HUD / menus / prompts / equipment / quest UI"]
        Audio["Sound assets + attenuation"]
        Cinematic["Opening level sequence"]
    end

    Input --> Character
    Character --> Stats
    Character --> Attack
    Character --> Equipment
    Character --> Quests
    Character --> Save
    Attack --> Weapons
    Attack --> Animation
    Interaction --> Quests
    Controllers --> Trees --> Behaviors
    Behaviors --> Character
    Stats --> UI
    Equipment --> UI
    Quests --> UI
    Character --> Animation
    Character --> Audio
    Cinematic --> Character
```

## Component inventory

| Concern | Primary assets/directories | Responsibility |
| --- | --- | --- |
| Player | `Content/ThirdPerson/Blueprints`, `Content/Characters/RPG_Character` | Character orchestration, locomotion, animation |
| Input | `Content/ThirdPerson/Input` | Enhanced Input mapping and action definitions |
| Combat | `Content/Blueprint/BPC_AttackSystem`, trace notifies, weapon assets | Attack flow, collision traces, ranged/melee integration |
| AI | `Content/AI` | Controllers, blackboards, behavior trees, tasks, services |
| Equipment | `Content/Equipment_System` | Item data, weapon actors, equipment slots, equipment UI |
| Quests | `Content/Quest_System` | Quest data, objectives, quest givers, dialogue, HUD |
| Persistence | `Content/Blueprint/BP_SaveGame` | Save-game data container |
| UI | `Content/UI` and system-specific `UI/` folders | HUD, menus, prompts, indicators, system views |
| World | `Content/ThirdPerson/Maps`, `Content/Maps`, `Content/Levels` | Playable maps and assembled environments |
| Cinematics | `Content/Cinematics` | Opening master sequence and shots |

## Runtime flow

1. `IMC_Default` maps player controls to individual input actions.
2. The player character coordinates traversal and delegates combat, equipment,
   quest, and stat responsibilities to Blueprint components.
3. Animation montages and animation notifies synchronize attacks, traces, hit
   reactions, assassination pairs, vaulting, and ranged actions.
4. AI controllers run role-specific behavior trees using shared services and
   tasks for perception-dependent state changes.
5. UMG widgets observe gameplay state and expose HUD, equipment, quest, menu,
   prompt, and boss-fight feedback.

## Safe organization rules

- Keep reusable gameplay logic in Blueprint actor components.
- Keep project-authored gameplay systems separate from imported asset packs.
- Move or rename `.uasset` and `.umap` packages only in Unreal Editor.
- After a move, fix redirectors, resave affected maps, and test a clean editor
  restart before committing.
- Commit related Blueprint changes together; binary diffs cannot be meaningfully
  reviewed line by line.
- Use Git LFS for all `Content/` assets and portfolio video files.

## Recommended next technical pass

1. Open the full LFS checkout in UE 5.4 and validate Blueprint compilation.
2. Document the exact input bindings from `IMC_Default`.
3. Validate save/load restoration for stats, equipment, and quest progress.
4. Package a Windows Development build and record warnings/errors.
5. Add a short gameplay smoke-test checklist for combat, AI, quests, equipment,
   menus, level transitions, and save/load.
