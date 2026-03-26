# Road Rush – Known Issues

> Track active bugs, workarounds, and future fixes here.
> Format: `[ID] [Severity] Title`

---

## Open Issues

### KI-001 · Medium · AI bikes steer with AddYawInput during cooldown

**Description:**  
`AAIController_Bike::ThinkTick()` calls `AddYawInput()` every `ThinkInterval`
seconds, but `AddYawInput` accumulates input until the next frame.  If the
think interval and frame rate are mismatched this can cause slight oversteer.

**Workaround:**  
Increase `ThinkInterval` to `0.5` to reduce accumulation frequency.

**Planned Fix:**  
Replace `AddYawInput` with a Blackboard-driven Behavior Tree steer value
consumed in `ABikePawn::Tick()`. See ROADMAP.md – v0.3.

---

### KI-002 · Low · Traffic vehicles may overlap at spawn

**Description:**  
`ARaceManager::SpawnTrafficVehicle()` uses `AdjustIfPossibleButSkip` collision
handling. In dense traffic situations, two vehicles can still occupy the same
lane slice.

**Workaround:**  
Reduce `MaxTrafficVehicles` to 4–6.

**Planned Fix:**  
Implement an object pool with lane occupancy tracking before spawning.

---

### KI-003 · Low · Health bar binding requires manual Blueprint setup

**Description:**  
`AGameHUD` exposes `GetHealthPercent()` as a BlueprintPure function, but the
UMG widget binding must be done manually inside `WBP_GameHUD`. There is no
auto-binding from C++.

**Workaround:**  
In `WBP_GameHUD`, use an **Event Tick** → call `GetHealthPercent()` → set
**HealthBar.Percent**.

**Planned Fix:**  
Add a Property Binding in the UMG widget and document the exact steps in
SETUP.md.

---

### ~~KI-004 · Medium · BikePawn CurrentSpeed was public (needed by GameHUD)~~

**Status: Resolved in v0.1**

`CurrentSpeed` and movement config properties (e.g. `TurnRate`) are intentionally
placed in the `public:` section of `ABikePawn` since they are `EditAnywhere /
BlueprintReadWrite` properties and are accessed by `AGameHUD` and
`AAIController_Bike`. This follows the standard UE5 pattern for configurable
UPROPERTY fields.

---

### KI-005 · Low · No game over screen implemented

**Description:**  
When the player dies, `OnRiderDeath()` Blueprint event fires but there is no
corresponding Game Over UI widget yet.

**Workaround:**  
Bind `OnRiderDeath` to a simple Blueprint that prints "Game Over" on screen.

**Planned Fix:**  
Implement `WBP_GameOver` widget and wire it up via the Game Mode. See
ROADMAP.md – v0.2.

---

## Resolved Issues

*(None yet – this project is in early prototype stage.)*

---

## Reporting New Issues

When filing a new bug, include:

1. **Steps to reproduce** (numbered list).
2. **Expected behaviour** vs **actual behaviour**.
3. **UE version** and **build configuration** (Development / Shipping).
4. Relevant `Output Log` lines (from `Saved/Logs/RoadRush.log`).
5. Screenshot or video if applicable.
