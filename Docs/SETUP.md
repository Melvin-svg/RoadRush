# Road Rush – Setup Guide

> Arcade motorcycle combat racing game built with Unreal Engine 5.

---

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Install Unreal Engine 5](#install-unreal-engine-5)
3. [Clone the Repository](#clone-the-repository)
4. [Open the Project](#open-the-project)
5. [Required Plugins](#required-plugins)
6. [Project Settings Overview](#project-settings-overview)
7. [First-Time Build](#first-time-build)
8. [Troubleshooting](#troubleshooting)

---

## Prerequisites

| Tool | Minimum Version | Download |
|------|----------------|----------|
| Unreal Engine | 5.3 | [Epic Games Launcher](https://www.unrealengine.com/download) |
| Visual Studio | 2022 (Windows) | [visualstudio.microsoft.com](https://visualstudio.microsoft.com/) |
| Xcode | 14+ (macOS) | Mac App Store |
| Git | 2.x | [git-scm.com](https://git-scm.com/) |
| Git LFS | 3.x | [git-lfs.github.com](https://git-lfs.github.com/) |

**Visual Studio Workloads Required:**
- Game development with C++
- .NET desktop development

---

## Install Unreal Engine 5

1. Download and install the **Epic Games Launcher**.
2. In the Launcher → **Unreal Engine** → **Library** tab.
3. Click **+** next to *Engine Versions*.
4. Select version **5.3.x** and click **Install**.
5. In the Install Options dialog, enable:
   - ✅ **Core Components**
   - ✅ **Starter Content** (optional but recommended)
   - ✅ **Templates and Feature Packs**
6. Wait for the download to complete (~20–40 GB).

---

## Clone the Repository

```bash
# Clone with Git LFS support
git clone https://github.com/Melvin-svg/RoadRush.git
cd RoadRush
git lfs pull   # downloads large binary assets
```

> **Note:** If you see missing `.uasset` files, run `git lfs install` first.

---

## Open the Project

### Option A – From Explorer / Finder
1. Navigate to the cloned folder.
2. Double-click **`RoadRush.uproject`**.
3. If prompted to rebuild modules, click **Yes**.

### Option B – From the Epic Games Launcher
1. Click **Launch** next to UE 5.3.
2. Go to **Recent Projects** → **Browse** → select `RoadRush.uproject`.

### Option C – Command Line
```bash
# Windows (adjust path to your UE5 install)
"C:\Program Files\Epic Games\UE_5.3\Engine\Binaries\Win64\UnrealEditor.exe" "path/to/RoadRush.uproject"
```

---

## Required Plugins

The following plugins are enabled in `RoadRush.uproject` and will be
auto-loaded when the project opens:

| Plugin | Purpose |
|--------|---------|
| **ChaosVehicles** | Physics-based vehicle movement & crash simulation |
| **AISupport** | Navigation mesh, AI controllers, Behavior Trees |
| **GameplayAbilities** | Extensible ability system (future combat expansions) |
| **EnhancedInput** | Modern input system used for all player controls |

To verify plugins are enabled:
1. Open the project in UE5.
2. **Edit → Plugins** → search for each plugin above.
3. Ensure the checkbox is ticked; restart the editor if you change anything.

---

## Project Settings Overview

### Input (Config/DefaultInput.ini)

| Action | Key (KB) | Gamepad |
|--------|----------|---------|
| Throttle | W | Right Trigger |
| Brake / Reverse | S / Space | Left Trigger / A Button |
| Steer | A / D | Left Stick X |
| Punch Left | Q | Left Bumper |
| Punch Right | E | Right Bumper |
| Kick Left | Z | X Button |
| Kick Right | C | B Button |

### Physics
- Physics is handled manually in `BikePawn.cpp` (not Chaos Vehicles) for
  tight arcade feel. Crashes use impulse-based ragdoll via Chaos Physics.

### Rendering
- Default renderer: **Lumen** (Global Illumination + Reflections).
- Target platform: Windows / Linux Desktop.

---

## First-Time Build

After opening the project UE5 will ask you to compile the C++ module:

1. Click **Yes** when prompted *"Would you like to rebuild now?"*.
2. Visual Studio / Rider will open and compile `RoadRush` module.
3. Watch the Output window; the build should complete in 1–3 minutes.

If the build fails, see [DEBUGGING.md](DEBUGGING.md) for common errors.

---

## Troubleshooting

| Problem | Solution |
|---------|---------|
| *Missing module RoadRush* | Right-click `RoadRush.uproject` → **Generate Visual Studio project files** → rebuild |
| *Git LFS assets show as text* | Run `git lfs install && git lfs pull` |
| *UE5 crashes on launch* | Verify GPU drivers are up to date; try disabling Lumen in Project Settings |
| *ChaosVehicles plugin not found* | Open Epic Launcher → UE 5.3 → Options → enable **Chaos** components |
| *EnhancedInput not found* | Edit → Plugins → search "Enhanced Input" → enable → restart |
