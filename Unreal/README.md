# LUPAX CITY — Unreal Engine 5 starter

This folder is a separate Unreal Engine 5.6 C++ starter. The existing Safari prototype at the repository root is intentionally left untouched.

## Included
- Third-person character pawn with spring-arm camera.
- Keyboard movement, mouse look and jump input.
- Starter game mode that spawns the LUPAX character.
- Basic input mappings.

## Open on a Windows development PC
1. Install Unreal Engine 5.6 through Epic Games Launcher.
2. Install Visual Studio 2022 with **Game development with C++** and the Windows SDK.
3. Download/clone this repository.
4. Right-click `LupaxCity.uproject` and generate Visual Studio project files if prompted.
5. Open `LupaxCity.uproject`, allow Unreal to compile the C++ module, then press Play.

## Important next production steps
This is a code foundation, not a finished realistic game. The realistic look requires licensed or original human character meshes, animations, vehicle assets, city environment assets, lighting, sound and level design. Add these in Unreal Editor; do not copy GTA/Warzone assets or code. Mobile/iPhone packaging requires a separate iOS build/signing workflow and an Apple development setup.
