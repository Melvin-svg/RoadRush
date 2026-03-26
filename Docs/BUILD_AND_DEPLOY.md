# Road Rush – Build & Deploy

---

## Table of Contents

1. [Build Configurations](#build-configurations)
2. [Windows Build Steps](#windows-build-steps)
3. [Linux Build Steps](#linux-build-steps)
4. [Optimisation Tips](#optimisation-tips)
5. [File Size Reduction](#file-size-reduction)
6. [Shipping vs Development Builds](#shipping-vs-development-builds)

---

## Build Configurations

| Configuration | Use Case | Size | Debug Info |
|---------------|----------|------|------------|
| **Debug** | Deep C++ debugging | Largest | Full |
| **Development** | Daily development, editor work | Large | Partial |
| **DebugGame** | Debug game code only (fast editor) | Large | Game only |
| **Shipping** | Final release to players | Smallest | None |

> **Recommendation:** Use **Development** during development. Package with
> **Shipping** for release.

---

## Windows Build Steps

### Step 1 – Prerequisites

- Unreal Engine 5.3 installed via Epic Games Launcher.
- Visual Studio 2022 with **Game development with C++** workload.
- At least 50 GB free disk space.

### Step 2 – Compile C++ Module

Open the project in UE5 Editor. If not already compiled:
```
Tools → Compile
```
Or from command line:
```bat
"C:\Program Files\Epic Games\UE_5.3\Engine\Build\BatchFiles\Build.bat" ^
    RoadRush Win64 Development ^
    -Project="path\to\RoadRush.uproject" ^
    -WaitMutex -FromMsBuild
```

### Step 3 – Package the Game

1. **File → Package Project → Windows (64-bit)**
2. Choose an output directory (e.g., `C:\RoadRush_Packaged`).
3. Wait for the cook & package process (~5–20 minutes).

Or via command line (UAT):
```bat
"C:\Program Files\Epic Games\UE_5.3\Engine\Build\BatchFiles\RunUAT.bat" ^
    BuildCookRun ^
    -project="path\to\RoadRush.uproject" ^
    -noP4 -platform=Win64 -clientconfig=Shipping ^
    -cook -allmaps -build -stage -pak -archive ^
    -archivedirectory="C:\RoadRush_Packaged"
```

### Step 4 – Test the Build

1. Navigate to `C:\RoadRush_Packaged\Windows\`.
2. Run `RoadRush.exe`.
3. Verify all levels load, input works, and no crashes occur.

---

## Linux Build Steps

### Prerequisites

- Ubuntu 20.04+ or similar distro.
- Clang 13+ (installed via `apt install clang`).
- UE5 source build or Installed Build for Linux.

### Compile

```bash
./Engine/Build/BatchFiles/Linux/Build.sh \
    RoadRush Linux Development \
    -Project="/path/to/RoadRush.uproject"
```

### Package

```bash
./Engine/Build/BatchFiles/RunUAT.sh \
    BuildCookRun \
    -project="/path/to/RoadRush.uproject" \
    -noP4 -platform=Linux -clientconfig=Shipping \
    -cook -allmaps -build -stage -pak -archive \
    -archivedirectory="/output/RoadRush_Linux"
```

---

## Optimisation Tips

### Texture Streaming

In `DefaultEngine.ini`:
```ini
[/Script/Engine.StreamingSettings]
s.PoolSize=2048
r.Streaming.PoolSize=2048
```

### Nanite

Enable Nanite on high-polygon static meshes (bikes, traffic vehicles) to
reduce draw calls automatically:
1. Open the mesh in Static Mesh Editor.
2. **Nanite Settings → Enable Nanite**.
3. Re-save the asset.

### Level Streaming

For long race tracks, split the level into streaming sub-levels:
1. **Window → Levels** → create sublevel for each road segment.
2. Mark them as **Blueprint-Loaded** and trigger load when the player approaches.

### Shadow Distance

Reduce cascaded shadow map distance for performance:
```ini
[/Script/Engine.RendererSettings]
r.Shadow.CSM.MaxCascades=2
r.Shadow.DistanceScale=0.8
```

### Physics

Disable physics simulation on traffic vehicles not near the player:
- Use `UPrimitiveComponent::SetSimulatePhysics(false)` when `DistToPlayer > 1000`.

---

## File Size Reduction

| Technique | Potential Saving |
|-----------|----------------|
| Strip debug symbols (Shipping build) | 30–50% binary size |
| Compress PAK files with Oodle | 20–40% asset size |
| Use BC7 texture compression | 50% vs uncompressed |
| Remove unused Engine content | 1–5 GB |
| Disable unused plugins | 50–500 MB per plugin |

### Enable Oodle Compression

In `DefaultEngine.ini`:
```ini
[/Script/UnrealEd.ProjectPackagingSettings]
bCompressed=True
```

### Exclude Specific Content

In `DefaultGame.ini`:
```ini
[/Script/UnrealEd.ProjectPackagingSettings]
+DirectoriesToNeverCook=(Path="/Game/TestMaps")
+DirectoriesToNeverCook=(Path="/Game/Unused")
```

---

## Shipping vs Development Builds

| Feature | Shipping | Development |
|---------|---------|-------------|
| UE_LOG output | ❌ Stripped | ✅ Available |
| `check()` / `ensure()` | ❌ Stripped | ✅ Active |
| Console commands | ❌ Disabled | ✅ Enabled |
| Debug draw calls | ❌ Stripped | ✅ Available |
| Performance | ✅ Fastest | Slightly slower |
| Binary size | ✅ Smallest | Larger |

### Shipping Build Checklist

Before packaging a Shipping build:

- [ ] All placeholder assets replaced with final art.
- [ ] Debug keys / cheats disabled (verify `WITH_EDITOR` guards in code).
- [ ] `DefaultGame.ini` points to the correct start map.
- [ ] Screen resolution defaults set in `DefaultGameUserSettings.ini`.
- [ ] Game tested end-to-end in Development build first.
- [ ] Version number updated in `RoadRush.uproject` (`"ProjectVersion"` field).
