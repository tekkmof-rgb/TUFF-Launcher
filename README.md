# Stonewake — survival sandbox

Stonewake is an original first-person survival sandbox prototype built with C++17 and raylib. It uses its own name and does not include copied assets from other games.

## Current vertical slice
- Procedural rolling island terrain, water, sky and simple vegetation.
- First-person movement and mouse look.
- Gather wood, stone, metal ore and sulfur ore.
- Place simple foundations and a door frame/door.
- Interact with a door and switch between unlocked, key-locked and code-locked states (prototype interaction).
- HUD with resources and controls.

## Build
CMake downloads raylib 5.5 during configuration.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

Run `build/Release/Stonewake.exe` (or the configuration's output path).

## Controls
- WASD: move
- Mouse: look
- Space: jump
- E: gather / interact
- B: place a foundation
- F: place a door
- L: cycle door lock mode
- Esc: release mouse / exit

This is an early playable foundation, not a finished commercial game. Save/load, full building snapping, survival needs, animals and multiplayer are planned for later milestones.
