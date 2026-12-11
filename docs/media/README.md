# RPG demo checkpoint

Watch online: [Save My RPG gameplay demo on YouTube](https://youtu.be/ZbrUgw7z-nw).

Current export: [SaveMyRPG_RPG_Demo_101s.mp4](SaveMyRPG_RPG_Demo_101s.mp4).
H.264/AAC, 1920x1080, 30 fps, approximately 101 seconds; tracked with Git LFS.

The original 12 recordings plus a newer day/night clip remain in the developer's
local demo folder. Edits and intermediate files remain under ignored RecoveryTest.
Only this final selected cut, preview, system card and source-name/time-range edit
list are versioned. Source files are not embedded in the edit list or uploaded.

The gameplay cut is 93 seconds plus an 8-second system card. Animals uses source
3-12s; the day/night ending uses 45-53s of `49秒之后.mp4`, excluding the return to
editor at 54s. Editor side panels were cropped; HUD and some debug lines remain.

Original audio is retained; no music was added. Audio has not been manually
reviewed end-to-end. Full-file video/audio decoding passed before this checkpoint.
The reel shows primarily Blueprint gameplay, not a complete native player migration.
The system card separately identifies the tested C++ attribute/persistence work.

## Earlier capture guidance

# Portfolio media capture guide

The repository currently contains no representative gameplay screenshots or
video. Capture media from a full Git LFS checkout in Unreal Engine 5.4 so every
image reflects the actual running project.

## Screenshot set

Capture 1920×1080 PNG images with consistent graphics settings:

1. `hero-combat.png` — player and enemy framed in the strongest environment.
2. `boss-encounter.png` — boss combat with the boss health UI visible.
3. `stealth-assassination.png` — paired assassination or investigation state.
4. `equipment-ui.png` — equipment screen with several populated slots.
5. `quest-dialogue.png` — NPC dialogue, quest prompt, or objective HUD.
6. `world-exploration.png` — a wide dungeon, shrine, or desert composition.

Keep debug overlays, editor selection outlines, and unrelated windows out of
the frame. Avoid using Marketplace promotional art as if it were gameplay.

## Demo video

Record a 60–90 second clip showing:

1. locomotion and camera control;
2. melee combo, block, and dodge;
3. bow or throwable interaction;
4. enemy AI changing from patrol/investigation to combat;
5. equipment and quest UI;
6. a boss or cinematic moment.

Use `gameplay-demo.mp4`. Video files in this directory are configured for Git
LFS; a hosted YouTube link is preferable for the main README.

## README integration

Once captures exist, place the six PNGs in this directory and add the hero shot
near the top of the root README:

```markdown
![Save My RPG combat](docs/media/hero-combat.png)
```

Add the remaining images as a compact two-column HTML table or a short gallery.
