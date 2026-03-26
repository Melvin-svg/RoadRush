# Road Rush – Debugging Guide

---

## Table of Contents

1. [Common Errors & Fixes](#common-errors--fixes)
2. [Debugging Blueprints](#debugging-blueprints)
3. [Debugging C++](#debugging-c)
4. [Logging with UE_LOG](#logging-with-ue_log)
5. [Performance Debugging](#performance-debugging)

---

## Common Errors & Fixes

### Build Errors

| Error | Cause | Fix |
|-------|-------|-----|
| `error: module 'RoadRush' could not be found` | Generated project files are stale | Right-click `.uproject` → **Generate Visual Studio project files** |
| `'EnhancedInputComponent' is not a member of...` | EnhancedInput module not added | Add `"EnhancedInput"` to `PublicDependencyModuleNames` in `RoadRush.Build.cs` |
| `Unresolved external symbol AAIController_Bike` | Missing `.cpp` or not included in module | Ensure `AIController_Bike.cpp` is in the `Source/RoadRush` folder |
| `Plugin 'ChaosVehicles' not found` | Plugin not installed | Epic Launcher → UE 5.3 → Options → install Chaos components |
| `'UUserWidget' incomplete type` | Missing `#include "Blueprint/UserWidget.h"` | Add the include to `GameHUD.cpp` |

### Runtime Errors

| Symptom | Cause | Fix |
|---------|-------|-----|
| Bike immediately crashes on spawn | Collision overlap at spawn location | Adjust spawn Z height; check `SpawnCollisionHandlingOverride` |
| Enemy bikes don't move | `AIControllerClass` not set | Set `AIControllerClass = AAIController_Bike::StaticClass()` in `EnemyBikePawn` constructor |
| HUD shows 0 speed always | `GameHUD::CacheReferences()` ran before pawn was possessed | Call `CacheReferences()` on a timer delay or via `APlayerController::OnPossess` override |
| Health bar never updates | `OnHealthChanged` delegate not bound to widget | Bind the delegate in WBP_GameHUD's Event Graph |
| Traffic vehicles overlap each other | Spawn collision check disabled | Change spawn override to `AdjustIfPossibleButDontSpawnIfColliding` |
| Game freezes on crash | Infinite loop in `ThinkTick` | Add early return guard: `if (!ControlledBike || !GetWorld()) return;` |

---

## Debugging Blueprints

### Print String

Add a **Print String** node to any Blueprint event to log messages to the
screen and output log:

```
[BeginPlay] → Print String ("BikePawn BeginPlay called", Duration=5s, Color=Yellow)
```

### Blueprint Breakpoints

1. Open the Blueprint you want to debug.
2. Right-click any node → **Add Breakpoint**.
3. Play in Editor – execution will pause at that node.
4. Use **Step Over / Step Into / Resume** in the toolbar.

### Watch Variables

In the Blueprint editor while paused at a breakpoint:
- Hover over any variable pin to see its current value.
- Use the **Variables** panel (left side) to watch values.

### Visualise Traces (Combat)

In `CombatComponent.cpp`, the `#if WITH_EDITOR` block draws a debug sphere at
the hit detection point. To see it:
1. Play in Editor.
2. Press `Q` / `E` / `Z` / `C` to attack.
3. A green (miss) or red (hit) sphere will appear briefly.

---

## Debugging C++

### Attaching Visual Studio Debugger

1. In Unreal Editor, go to **Tools → Debug → Attach to Process…**
2. Select the `UE5Editor` process.
3. In Visual Studio, set breakpoints in your `.cpp` files.
4. Play in Editor to trigger them.

Alternatively, launch from Visual Studio:
1. Set `RoadRushEditor` as the startup project.
2. Press **F5** – VS will launch the editor with the debugger attached.

### Crash Dumps (Windows)

UE5 crash dumps are saved to:
```
%LocalAppData%\Microsoft\Windows\WER\ReportQueue\
%AppData%\Unreal Engine\AutoReporter\CrashReportClient\
```

Open `.dmp` files in Visual Studio (File → Open → Crash Dump).

### Useful UE Macros

```cpp
// Assert with message
check(PlayerBike != nullptr);

// Soft assert (logs and continues)
ensure(HealthComp != nullptr);

// Validate with early return
if (!ensureMsgf(HealthComp, TEXT("HealthComp is null on %s"), *GetName()))
{
    return;
}
```

---

## Logging with UE_LOG

### Log Categories

```cpp
// Verbose: spammy per-frame data (hidden in shipping)
UE_LOG(LogTemp, Verbose, TEXT("Speed: %.1f"), CurrentSpeed);

// Log: normal info messages
UE_LOG(LogTemp, Log, TEXT("Race started"));

// Warning: something unexpected but recoverable
UE_LOG(LogTemp, Warning, TEXT("PlayerBike is null, skipping HUD update"));

// Error: serious problem
UE_LOG(LogTemp, Error, TEXT("CombatComponent owner is invalid!"));
```

### Defining a Custom Log Category

In `RoadRush.h`:
```cpp
DECLARE_LOG_CATEGORY_EXTERN(LogRoadRush, Log, All);
```

In `RoadRush.cpp`:
```cpp
DEFINE_LOG_CATEGORY(LogRoadRush);
```

Then use:
```cpp
UE_LOG(LogRoadRush, Log, TEXT("BikePawn: speed = %.1f"), CurrentSpeed);
```

### Viewing Logs

- **In Editor:** Window → Developer Tools → **Output Log**
- **Log file:** `Saved/Logs/RoadRush.log`
- **Filter logs:** type `LogRoadRush` in the Output Log search box

### Enabling Verbose Logs

In `Config/DefaultEngine.ini`:
```ini
[Core.Log]
LogRoadRush=Verbose
LogTemp=Verbose
```

---

## Performance Debugging

### stat Commands (in-game console `~`)

```
stat fps           - Frames per second
stat unit          - CPU / GPU / frame time
stat game          - Per-system game thread timing
stat scenerendering - Render thread breakdown
stat physics       - Physics simulation time
stat ai            - AI tick budget
```

### Profile with Unreal Insights

1. Build in **Development** configuration.
2. Launch the game with `-trace=cpu,gpu,frame` argument.
3. Open **Unreal Insights** from the Epic Launcher or command line.
4. Connect to the running session.

### Common Performance Issues

| Issue | Symptom | Fix |
|-------|---------|-----|
| Too many traffic vehicles | Frame rate drops when many cars on screen | Reduce `MaxTrafficVehicles` in RaceManager |
| AI traces per frame | Stutters at high enemy count | Increase `ThinkInterval` (0.5s instead of 0.25s) |
| Draw calls | GPU time high | Merge static meshes; use LODs |
| Garbage collection | Periodic hitch | Pre-allocate traffic pool instead of spawn/destroy |

### LOD Setup for Traffic Vehicles

1. In the Static Mesh Editor, open a traffic vehicle mesh.
2. LOD Settings → Auto LOD generation.
3. Set **LOD0** (full detail) distance to 1500 cm.
4. Set **LOD1** (reduced) distance to 3000 cm.
5. Enable **Nanite** for static meshes when targeting high-end hardware.
