# Road Rush – Architecture

---

## Table of Contents

1. [High-Level Overview](#high-level-overview)
2. [Bike System](#bike-system)
3. [Combat System](#combat-system)
4. [Health System](#health-system)
5. [AI System](#ai-system)
6. [Traffic System](#traffic-system)
7. [Race Manager](#race-manager)
8. [HUD System](#hud-system)
9. [Class Dependency Diagram](#class-dependency-diagram)

---

## High-Level Overview

Road Rush uses a **hybrid Blueprint + C++** architecture:

- **C++ (core):** Performance-critical loops, component logic, AI ticking.
- **Blueprints (gameplay):** Visual effects, sound cues, level events, UI widgets.

```
┌─────────────────────────────────────────────────────────┐
│                    Unreal Engine 5                       │
│                                                         │
│   ┌──────────┐   ┌────────────────────────────────┐     │
│   │ BikePawn │──▶│ CombatComponent  HealthComponent│     │
│   └──────────┘   └────────────────────────────────┘     │
│        │                                                │
│        │ spawns/interacts                               │
│        ▼                                                │
│   ┌─────────────┐     ┌──────────────────┐             │
│   │ RaceManager │────▶│ TrafficVehicle   │             │
│   └─────────────┘     │ EnemyBikePawn    │             │
│        │              └──────────────────┘             │
│        │                       ▲                       │
│        │              ┌────────┴────────┐              │
│        │              │ AIController_Bike│              │
│        │              └─────────────────┘              │
│        ▼                                               │
│   ┌─────────┐                                          │
│   │ GameHUD │  (reads speed, health, position)         │
│   └─────────┘                                          │
└─────────────────────────────────────────────────────────┘
```

---

## Bike System

**Files:** `BikePawn.h / .cpp`  
**Blueprint:** `Blueprints/BP_BikePawn`

### Responsibilities

| Feature | Implementation |
|---------|---------------|
| Throttle / braking | `UpdateMovement()` – manual velocity integration (not Chaos Vehicles) |
| Steering | Yaw rotation scaled by speed fraction |
| Lean animation | Roll angle interpolated from steer input in `UpdateLean()` |
| Camera follow | `USpringArmComponent` + `UCameraComponent` |
| Input binding | Enhanced Input system via `SetupPlayerInputComponent()` |
| Crash detection | `NotifyHit()` callback – triggers ragdoll event |

### Movement Flow

```
Player Input (WASD / Gamepad)
      │
      ▼
Enhanced Input → HandleThrottle / HandleSteer / HandleBrake
      │
      ▼
UpdateMovement(DeltaTime)
  ├── CurrentSpeed += Acceleration * Throttle * DeltaTime
  ├── CurrentSpeed -= Deceleration * DeltaTime  (coast)
  ├── CurrentSpeed -= BrakeForce * DeltaTime    (brake)
  └── AddActorWorldOffset(Forward * Speed * DeltaTime, bSweep=true)
      │
      ▼
UpdateLean(DeltaTime)
  └── BikeMesh.Roll = Lerp(CurrentLean, TargetLean, LeanSpeed * DeltaTime)
```

---

## Combat System

**Files:** `CombatComponent.h / .cpp`  
**Attached to:** `BikePawn`, `EnemyBikePawn`

### Responsibilities

- Perform left/right punch and kick attacks.
- Sphere-sweep hit detection to find nearby actors.
- Apply damage via `UGameplayStatics::ApplyDamage`.
- Apply knockback impulse to physics-simulating actors.
- Enforce attack cooldown.

### Attack Flow

```
Input (Q/E/Z/C or Gamepad)
      │
      ▼
CombatComponent::PerformPunch(Side) or PerformKick(Side)
      │
      ▼
PerformAttack(Side, Type, Damage, Reach)
  ├── Guard: bIsAttacking? → return
  ├── Build TraceStart / TraceEnd with lateral offset
  ├── World.SweepMultiByChannel(ECC_Pawn, Sphere)
  ├── For each HitActor:
  │     ├── GameplayStatics::ApplyDamage → HealthComponent::ApplyDamage
  │     └── PrimComp->AddImpulse(Knockback)
  ├── OnAttackHit.Broadcast(HitActor, Type, Damage)
  └── SetTimer(AttackCooldownTimer, AttackCooldown)
```

---

## Health System

**Files:** `HealthComponent.h / .cpp`  
**Used by:** `BikePawn`, `EnemyBikePawn`, `TrafficVehicle`

### Responsibilities

- Maintain `CurrentHealth` / `MaxHealth`.
- Expose `ApplyDamage()` and `Heal()`.
- Fire `OnHealthChanged` delegate (used by HUD widget).
- Fire `OnDeath` delegate (triggers crash / ragdoll / game over).
- Optional auto-bind to `AActor::OnTakeAnyDamage`.

### State Machine

```
Full Health (100)
      │ ApplyDamage()
      ▼
Damaged (0 < HP < Max)
  ├── OnHealthChanged.Broadcast()
  └── HP <= 0 ?
        │ Yes
        ▼
      Dead
        ├── bIsDead = true
        └── OnDeath.Broadcast()
```

---

## AI System

**Files:** `AIController_Bike.h / .cpp`, `EnemyBikePawn.h / .cpp`  
**Blueprint:** `Blueprints/BP_EnemyBikePawn`

### Responsibilities

- `AAIController_Bike` runs a `ThinkTick()` timer every 0.25 s.
- Obstacle avoidance: three parallel forward raycasts (left / centre / right).
- Chase: steers toward player position, blended by `AggressionLevel`.
- Attack: calls `EnemyBikePawn::AttackTarget()` when within `AttackRange`.

### AI Think Loop

```
ThinkTick() [every 0.25s]
  │
  ├── ComputeObstacleAvoidanceSteer()
  │     └── 3x LineTrace ahead → return steer direction
  │
  ├── ComputeSteerToward(PlayerLocation)
  │     └── Dot(RightVector, ToPlayer) → steer value
  │
  ├── SteerValue = Lerp(AvoidanceSteer, ChaseSteer, AggressionLevel)
  │
  ├── AddMovementInput(Forward, 1.0)
  ├── AddYawInput(SteerValue * TurnRate * Interval)
  │
  └── IsInAttackRange(Player)?
        └── Yes → AttackTarget(Player)
```

---

## Traffic System

**Files:** `TrafficVehicle.h / .cpp`  
**Blueprint:** `Blueprints/BP_TrafficVehicle`  
**Manager:** `ARaceManager` spawns and despawns traffic.

### Responsibilities

- Drive at constant speed in a fixed lane.
- Automatically despawn when too far behind the player.
- Support `WithTraffic` (same direction) and `AgainstTraffic` (oncoming).
- Receive damage and fire `OnVehicleDestroyed` on death.

### Lane Layout

```
Road (top-down view):
 ┌──────────────────────────────────────────────┐
 │  Lane 0  │  Lane 1  │  Lane 2  │  Lane 3    │
 │ (left)   │          │          │  (right)   │
 │←← ←← ←← │ →→ →→ →→ │ →→ →→ →→ │ ←← ←← ←←  │
 └──────────────────────────────────────────────┘
     Oncoming   Player travels this way →
```

---

## Race Manager

**Files:** `RaceManager.h / .cpp`

### Responsibilities

- Spawn enemy bikes on race start.
- Spawn traffic vehicles ahead of the player on a timer.
- Track race positions by comparing X-axis (forward) distance.
- Broadcast `OnPositionChanged` and `OnRaceFinished`.

---

## HUD System

**Files:** `GameHUD.h / .cpp`  
**Blueprint widget:** `Content/UI/WBP_GameHUD` (create in editor)

### Data Flow

```
BikePawn.CurrentSpeed ──▶ GameHUD::GetSpeedKph() ──▶ WBP_GameHUD (SpeedText)
HealthComponent.HP    ──▶ GameHUD::GetHealthPercent() ──▶ WBP_GameHUD (HealthBar)
RaceManager.Position  ──▶ GameHUD::GetPositionText()  ──▶ WBP_GameHUD (PositionText)
```

---

## Class Dependency Diagram

```
ABikePawn
├── UStaticMeshComponent   (BikeMesh)
├── USpringArmComponent    (SpringArm)
├── UCameraComponent       (FollowCamera)
├── UCombatComponent  ─────────────────────────────────────┐
│     └── calls ApplyDamage on HealthComponent of target   │
├── UHealthComponent                                       │
│     ├── OnHealthChanged → GameHUD updates                │
│     └── OnDeath         → BikePawn crashes               │
└── Enhanced Input ────────────────────────────────────────┘

AEnemyBikePawn  (extends ABikePawn)
└── AAIController_Bike
      ├── line traces for obstacle avoidance
      └── calls EnemyBikePawn::AttackTarget()

ATrafficVehicle
├── UStaticMeshComponent
└── UHealthComponent

ARaceManager
├── spawns  ATrafficVehicle
├── spawns  AEnemyBikePawn
└── tracks  ABikePawn (player)

AGameHUD
├── reads   ABikePawn::CurrentSpeed
├── reads   UHealthComponent
└── reads   ARaceManager::GetPlayerPosition()
```
