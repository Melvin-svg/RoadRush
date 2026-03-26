# Road Rush – Blueprints

This folder contains Unreal Engine Blueprint assets.

> **Note:** `.uasset` binary files are stored with **Git LFS**.
> Run `git lfs pull` after cloning to download them.

---

## Blueprint List

| Blueprint | Parent C++ Class | Description |
|-----------|-----------------|-------------|
| `BP_BikePawn` | `ABikePawn` | Player motorcycle with mesh, input actions, and camera assigned |
| `BP_EnemyBikePawn` | `AEnemyBikePawn` | Enemy racer with AI controller and aggression settings |
| `BP_TrafficVehicle` | `ATrafficVehicle` | Traffic car/truck with vehicle mesh and lane settings |
| `BP_GameHUD` | `AGameHUD` | HUD actor that creates and manages the `WBP_GameHUD` UMG widget |

---

## Setup Instructions

### BP_BikePawn

1. Create a new Blueprint class, parent = `BikePawn`.
2. In **Components**, assign a Static Mesh (or Skeletal Mesh) to **BikeMesh**.
3. In **Details → RoadRush | Input**, assign:
   - `DefaultMappingContext` → `IMC_Default` (create in `Content/Input/`)
   - `ThrottleAction` → `IA_Throttle`
   - `BrakeAction` → `IA_Brake`
   - `SteerAction` → `IA_Steer`
   - `PunchLeftAction` → `IA_PunchLeft`
   - etc.
4. In the **Event Graph**, implement `OnBikeCrash` and `OnRiderDeath` events
   (play particles, sounds, call `ResetAfterCrash` after a delay).

### BP_EnemyBikePawn

1. Create a new Blueprint class, parent = `EnemyBikePawn`.
2. Assign a mesh similar to BP_BikePawn.
3. In **Details → RoadRush | AI**, tune:
   - `AggressionLevel` (0 = passive, 1 = always attacking)
   - `AttackRange` (cm)
   - `PreferredLane` (0–3)
4. The `AIControllerClass` defaults to `AAIController_Bike`; no change needed.

### BP_TrafficVehicle

1. Create a new Blueprint class, parent = `TrafficVehicle`.
2. Assign a car or truck Static Mesh to **VehicleMesh**.
3. Set `DriveSpeed`, `LaneIndex`, and `Direction` in Details.
4. Implement `OnVehicleDestroyed` to play an explosion effect.

### BP_GameHUD

1. Create a new Blueprint class, parent = `GameHUD`.
2. Assign `HUDWidgetClass` to your `WBP_GameHUD` UMG widget.
3. Set this Blueprint as the **HUD Class** in your Game Mode.

---

## Creating Input Mapping Context (IMC_Default)

1. Content Browser → right-click → **Input → Input Mapping Context**.
2. Name it `IMC_Default`.
3. Add entries for each action:
   - `IA_Throttle` → Key: `W`
   - `IA_Brake` → Key: `Space`
   - `IA_Steer` → Key: `A` (scale -1) and `D` (scale +1)
   - `IA_PunchLeft` → Key: `Q`
   - `IA_PunchRight` → Key: `E`
   - `IA_KickLeft` → Key: `Z`
   - `IA_KickRight` → Key: `C`
4. Assign `IMC_Default` to **BP_BikePawn → DefaultMappingContext**.
