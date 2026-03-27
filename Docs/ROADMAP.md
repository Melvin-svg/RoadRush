# Road Rush – Roadmap

> Planned features, improvements, and version milestones.

---

## Version History

| Version | Status | Summary |
|---------|--------|---------|
| v0.1 | ✅ Current | Core systems skeleton (Bike, Combat, Health, AI, Traffic, HUD, Docs) |

---

## v0.2 – Playable Prototype

**Target:** First end-to-end playable race.

- [ ] Create starter level (`Maps/RaceTrack_01`) with highway environment.
- [ ] Add player motorcycle Static Mesh (placeholder box → real asset).
- [ ] Add traffic vehicle Static Meshes (car + truck variants).
- [ ] Implement `WBP_GameHUD` UMG widget with speed, health bar, position.
- [ ] Implement `WBP_GameOver` screen triggered by `OnRiderDeath`.
- [ ] Add basic engine audio (Audio Component on BikePawn, pitch scales with speed).
- [ ] Add crash sound effect and particle effect on `OnBikeCrash`.
- [ ] Add melee hit sound and screen shake via `OnAttackHit`.
- [ ] Wire `RaceManager::StartRace()` to a countdown Blueprint.
- [ ] Basic finish line trigger volume that fires `OnRaceFinished`.

---

## v0.3 – AI & Combat Polish

- [ ] Replace `AAIController_Bike` timer loop with a full **Behavior Tree**.
  - Blackboard keys: `PlayerLocation`, `ObstacleAhead`, `ShouldAttack`.
  - Tasks: `BTTask_Throttle`, `BTTask_Steer`, `BTTask_Attack`.
- [ ] Add difficulty levels (Easy / Medium / Hard) that adjust `AggressionLevel`.
- [ ] Implement combo system: consecutive hits within 2 s → combo multiplier.
- [ ] Add weapon pickups on road (chain, bat) that replace basic punch/kick.
- [ ] Enemy bikes use `GetWeapon()` to vary their attacks.

---

## v0.4 – Traffic & Level Expansion

- [ ] Spline-following traffic vehicles (replace manual X-axis translation).
- [ ] Traffic object pool to avoid spawn/destroy GC hitches (fix KI-002).
- [ ] Multiple lane configurations (highway, city, mountain road).
- [ ] Procedural traffic density scaling with distance.
- [ ] Level 2: night racing with headlights and dynamic shadows.
- [ ] Destructible barriers and road hazards (oil slicks, broken glass).

---

## v0.5 – Crash & Ragdoll System

- [ ] Full ragdoll on player death using Chaos Physics.
  - Blend from animation to physics simulation.
  - Camera stays behind the ragdolling body.
- [ ] Enemy ragdoll when health reaches zero.
- [ ] Bike destruction: separate wheel / frame physics on hard crash.
- [ ] Respawn system: fade out → reset at last checkpoint → fade in.
- [ ] Checkpoint system saving progress through the race.

---

## v0.6 – UI & Menus

- [ ] Main menu (`WBP_MainMenu`): Play, Options, Quit.
- [ ] Race selection screen with track thumbnails.
- [ ] End-of-race results screen (position, time, hits landed).
- [ ] Pause menu with resume, restart, quit options.
- [ ] Settings menu: resolution, quality presets, audio volume.

---

## v0.7 – Sound & Visual Polish

- [ ] Spatial audio for traffic, engine, and combat sounds.
- [ ] Doppler effect on passing vehicles.
- [ ] Wind audio scales with speed.
- [ ] Nitro boost ability (limited use, visual flame trail).
- [ ] Screen-space effects: motion blur, lens flare at high speed.
- [ ] Lumen GI tweaks for the highway level.

---

## v1.0 – Release Candidate

- [ ] All v0.x features complete and stable.
- [ ] Full QA pass on Windows and Linux.
- [ ] Shipping build < 2 GB.
- [ ] Accessibility: key remapping fully functional.
- [ ] Full documentation review (all /Docs files up to date).
- [ ] KNOWN_ISSUES.md – zero Critical / High severity open issues.
- [ ] Store page assets (screenshots, trailer, icon).

---

## Future Ideas (Post v1.0)

- Multiplayer split-screen (2 players).
- Online leaderboards.
- Custom bike skins / upgrades shop.
- Mobile port (Android / iOS).
- Controller haptic feedback.
- Mod support via Blueprint override hooks.
