# Road Rush

> Arcade-style motorcycle combat racing game built with **Unreal Engine 5**.
> Inspired by the classic *Road Rash* series.

---

## Quick Start

1. Install **Unreal Engine 5.3** via the Epic Games Launcher.
2. Clone this repo: `git clone https://github.com/Melvin-svg/RoadRush.git`
3. Double-click `RoadRush.uproject` → click **Yes** to rebuild modules.
4. See **[Docs/SETUP.md](Docs/SETUP.md)** for full setup instructions.

---

## Features

| System | Status |
|--------|--------|
| 🏍 Motorcycle pawn (acceleration, steering, lean) | ✅ v0.1 |
| 🥊 Combat (punch / kick with hit detection) | ✅ v0.1 |
| ❤️ Health & damage system | ✅ v0.1 |
| 🚗 AI traffic vehicles | ✅ v0.1 |
| 🤖 Enemy AI racers | ✅ v0.1 |
| 🏁 Race manager & position tracking | ✅ v0.1 |
| 🖥 HUD (speed, health, position) | ✅ v0.1 |
| 💥 Crash & ragdoll system | 🔄 v0.5 |
| 🎵 Sound system | 🔄 v0.2 |
| 🗺 Level design | 🔄 v0.2 |

---

## Project Structure

```
RoadRush/
├── Source/RoadRush/          C++ classes
│   ├── BikePawn              Player motorcycle pawn
│   ├── EnemyBikePawn         AI enemy racer
│   ├── TrafficVehicle        AI traffic car/truck
│   ├── CombatComponent       Melee combat (punch/kick)
│   ├── HealthComponent       Health, damage, death
│   ├── GameHUD               In-game UI
│   ├── RaceManager           Race state & traffic spawner
│   └── AIController_Bike     AI steering & attack logic
├── Blueprints/               BP_BikePawn, BP_Enemy, BP_Traffic, BP_HUD
├── Content/                  Meshes, textures, audio, maps
├── Config/                   Engine, Game, Input .ini files
└── Docs/                     Developer documentation
    ├── SETUP.md
    ├── CONTROLS.md
    ├── ARCHITECTURE.md
    ├── DEBUGGING.md
    ├── BUILD_AND_DEPLOY.md
    ├── KNOWN_ISSUES.md
    └── ROADMAP.md
```

---

## Documentation

| Doc | Description |
|-----|-------------|
| [SETUP.md](Docs/SETUP.md) | Install UE5, open project, required plugins |
| [CONTROLS.md](Docs/CONTROLS.md) | Keyboard, gamepad, and debug key bindings |
| [ARCHITECTURE.md](Docs/ARCHITECTURE.md) | System design and class diagrams |
| [DEBUGGING.md](Docs/DEBUGGING.md) | Common errors, logging, performance tips |
| [BUILD_AND_DEPLOY.md](Docs/BUILD_AND_DEPLOY.md) | Package and ship the game |
| [KNOWN_ISSUES.md](Docs/KNOWN_ISSUES.md) | Active bugs and workarounds |
| [ROADMAP.md](Docs/ROADMAP.md) | Planned features and milestones |

---

## Controls (Quick Reference)

| Key | Action |
|-----|--------|
| `W` | Throttle |
| `S` | Brake |
| `A` / `D` | Steer |
| `Space` | Hard brake |
| `Q` / `E` | Punch left / right |
| `Z` / `C` | Kick left / right |

---

## License

MIT – see [LICENSE](LICENSE) for details.