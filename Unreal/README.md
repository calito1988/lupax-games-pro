# LUPAX CITY — Unreal Engine 5 starter

This folder is a separate Unreal Engine 5.6 C++ starter. The existing Safari prototype at the repository root is intentionally left untouched.

## Included
- Third-person character pawn with spring-arm follow camera.
- Keyboard movement (WASD), mouse look, jump and sprint (hold Left Shift).
- Procedurally generated starter city: ground, intersecting roads and varied block buildings.
- City generator starts with the game mode; its block count, block size and road width can be adjusted on the actor.
- Starter game mode and basic input mappings.

## Controls (PC)
- W / A / S / D: move
- Mouse: camera look
- Space: jump
- Hold Left Shift: sprint

## Open on a Windows development PC
1. Install Unreal Engine 5.6 through Epic Games Launcher.
2. Install Visual Studio 2022 with **Game development with C++** and the Windows SDK.
3. Download/clone this repository.
4. Open `Unreal/LupaxCity.uproject` with Unreal Engine.
5. Allow Unreal to compile the C++ module, then press Play.

## Important
This is a code foundation, not a finished realistic game and it has not been compiled or play-tested in Unreal here. The generated city currently uses simple engine cube meshes as placeholder buildings and roads. A realistic look requires original or properly licensed architecture, materials, human character meshes, animations, vehicle assets, lighting, sound and level design. Do not copy GTA/Warzone assets or code.

The Safari web prototype is separate. GitHub Pages cannot run an Unreal game build. Mobile/iPhone packaging requires a separate iOS build/signing workflow and an Apple development setup.
