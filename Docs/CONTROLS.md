# Road Rush – Controls Reference

---

## Table of Contents

1. [Keyboard & Mouse](#keyboard--mouse)
2. [Gamepad (Xbox / PlayStation)](#gamepad)
3. [Combat Controls](#combat-controls)
4. [Debug Keys](#debug-keys)

---

## Keyboard & Mouse

### Movement

| Key | Action |
|-----|--------|
| `W` | Throttle (accelerate) |
| `S` | Decelerate / reverse (light brake) |
| `A` | Steer left |
| `D` | Steer right |
| `Space` | Hard brake |

### Combat

| Key | Action |
|-----|--------|
| `Q` | Punch left |
| `E` | Punch right |
| `Z` | Kick left |
| `C` | Kick right |

### System

| Key | Action |
|-----|--------|
| `Esc` | Pause / menu |
| `Enter` | Confirm / start race |

---

## Gamepad

Compatible with Xbox One, Xbox Series, PlayStation 4/5 controllers
via Steam Input or Windows native.

### Movement

| Input | Action |
|-------|--------|
| Right Trigger (RT/R2) | Throttle |
| Left Trigger (LT/L2) | Brake |
| Left Stick (X axis) | Steer left / right |

### Combat

| Button | Action |
|--------|--------|
| Left Bumper (LB/L1) | Punch left |
| Right Bumper (RB/R1) | Punch right |
| X / Square | Kick left |
| B / Circle | Kick right |

### System

| Button | Action |
|--------|--------|
| A / Cross | Confirm |
| Start / Options | Pause |
| D-Pad Up/Down | Navigate menus |

---

## Combat Controls

### Punch

- **Range:** ~120 cm lateral reach.
- **Damage:** 20 HP base.
- **Cooldown:** 0.5 seconds.
- **Effect:** Knocks back hit actors; triggers hit reaction animation in Blueprints.

### Kick

- **Range:** ~100 cm lateral reach.
- **Damage:** 35 HP base.
- **Cooldown:** 0.5 seconds (shared with punch).
- **Effect:** Higher damage, shorter reach than punch; good for tight situations.

### Tips

- Attack enemies on the **same side** they approach from for maximum effect.
- You can punch traffic vehicles to create gaps between them.
- Enemies have the same combat system—stay out of their attack range!

---

## Debug Keys

> These shortcuts only work in **Development** and **Debug** builds.
> They are stripped from Shipping builds automatically.

| Key | Debug Action |
|-----|-------------|
| `F1` | Toggle debug HUD overlay (speed, position, AI state) |
| `F2` | Toggle AI line-of-sight and trace visualisation |
| `F3` | Spawn one traffic vehicle directly ahead |
| `F4` | Spawn one enemy bike at player location |
| `F5` | Restore player health to full |
| `F6` | Kill player immediately (test death/crash flow) |
| `F7` | Print all active racers and their positions to screen |
| `~` (tilde) | Open Unreal console |

### Useful Console Commands

```
# Show frame rate
stat fps

# Show detailed timing
stat unit

# Toggle collision display
show collision

# Teleport to world origin
teleport 0 0 200

# Set game speed (0.5 = half speed, for debugging)
slomo 0.5

# Spawn a traffic vehicle at cursor
ce SpawnTraffic
```

---

## Remapping Controls

Controls can be rebound in:

1. **In-game:** Settings → Controls → press the action → press new key.
2. **Config file:** Edit `Config/DefaultInput.ini` (legacy input system).
3. **Enhanced Input:** Create or modify `InputMappingContext` assets in
   `Content/Input/` and reassign `DefaultMappingContext` on BP_BikePawn.
