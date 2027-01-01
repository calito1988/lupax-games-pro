# LUPAX CITY — Unreal Engine 5 starter

This folder is a separate Unreal Engine 5.6 C++ starter. The existing Safari prototype at the repository root is intentionally left untouched.

## Included
- Third-person player character with follow camera.
- Keyboard movement (WASD), mouse look, jump and sprint (hold Left Shift).
- Procedurally generated starter city with roads and placeholder block buildings.
- A basic arcade-style car pawn spawned near the player.
- Press E near the car to enter; use W/S to accelerate or reverse, A/D to steer, and mouse to turn the camera.
- Press E again to exit the car.

## Controls (PC)
- W / A / S / D: walk; in car, accelerate/reverse and steer
- Mouse: camera look
- Space: jump
- Hold Left Shift: sprint
- E: enter or exit a nearby car

## Open on a Windows development PC
1. Install Unreal Engine 5.6 through Epic Games Launcher.
2. Install Visual Studio 2022 with **Game development with C++** and the Windows SDK.
3. Download/clone this repository.
4. Open `Unreal/LupaxCity.uproject` with Unreal Engine.
5. Allow Unreal to compile the C++ module, then press Play.

## Important
This is a code foundation, not a finished realistic game and it has not been compiled or play-tested in Unreal here. The city buildings and car body currently use simple engine cube meshes as placeholders; driving is arcade-style and is not a full vehicle-physics simulation. A realistic look requires original or properly licensed architecture, materials, human character meshes, animations, vehicle models, lighting, sound and level design. Do not copy GTA/Warzone assets or code.

The Safari web prototype is separate. GitHub Pages cannot run an Unreal game build. Mobile/iPhone packaging requires a separate iOS build/signing workflow and an Apple development setup.
