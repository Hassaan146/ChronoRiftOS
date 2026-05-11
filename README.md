# ⚔️ ChronoRift — Turn-Based Battle System

> A multi-process turn-based RPG built in C++ using POSIX shared memory, signals, pthreads, and SFML — demonstrating core Operating Systems concepts through a fully playable game.

---

## Overview

ChronoRift is a terminal-and-GUI RPG where heroes battle waves of NPCs across a turn-based engine coordinated by three **separate OS processes** communicating exclusively through **POSIX shared memory**. No sockets, no pipes for game state — just `shm_open`, `mmap`, a process-shared mutex, and UNIX signals.

The game supports solo play (1–4 heroes vs NPCs) and multiplayer (2 players vs NPCs), a 20-slot inventory system with contiguous slot allocation, three legendary artifacts, deadlock detection, stun mechanics, and real-time attack animations — all rendered via SFML.

---

## Architecture — Three Processes

| Process | Binary | Role |
|---------|--------|------|
| **Arbiter** | `arbiter_app` | Creates shared memory, owns the SFML window, runs the scheduler, renders all UI, monitors for deadlock |
| **HIP** (Hero Input Process) | `hip_app` | Handles all player input and hero actions — Strike, Exhaust, Heal, Use Weapon, Swap, Skip, Quit |
| **ASP** (Autonomous Strategy Process) | `asp_app` | Drives NPC AI; each NPC runs on its own `pthread`; suspended via `SIGSTOP`/`SIGCONT` for stuns and ultimate abilities |

All three processes attach to the same `/chrono_shm` segment and synchronize via a `PTHREAD_PROCESS_SHARED` mutex embedded directly in `GameState`.

---

## OS Concepts Demonstrated

| Concept | Where |
|---------|-------|
| **POSIX Shared Memory** (`shm_open`, `mmap`) | `GameState` shared across all three processes |
| **Process-Shared Mutex** (`PTHREAD_PROCESS_SHARED`) | Every read/write to `GameState` is mutex-guarded |
| **pthreads** | Each NPC in ASP runs on its own thread |
| **Signals** (`SIGSTOP`, `SIGCONT`, `SIGTERM`, `SIGALRM`) | Stun (3s NPC freeze), Ultimate ability (10s suspension), Quit handshake |
| **Deadlock Detection** | Arbiter monitors circular waits on legendary artifacts (`wants_artifact_id` + `holds_weapon_id`); forces release on detection |
| **NPC Turn Timeout** | If ASP doesn't submit a move within 3 seconds, Arbiter assumes Skip |

---

## Gameplay

### Combat Actions (Hero Turn)
- **Strike** — Attack a target NPC for `hero.damage` HP
- **Exhaust** — Spend stamina for a heavy attack
- **Heal** — Restore HP; costs a turn
- **Use Weapon** — Select a weapon from inventory and attack; stun-capable weapons freeze the NPC for 3 seconds
- **Swap In** — Pull a weapon from long-term storage into the 20-slot inventory
- **Skip** — Pass the turn
- **Quit** — Sends `SIGTERM` to Arbiter and exits cleanly

### Win / Loss Conditions
- **Win** — Defeat 10 enemies total (across waves)
- **Loss** — All heroes reach 0 HP

### Wave System
NPCs spawn in two waves. The first wave is a random split; the second wave fills the remainder to 10 total enemies.

---

## Weapon System

8 fixed weapons + 1 surprise legendary (Eclipse Relic), each occupying a contiguous block of slots in a hero's 20-slot inventory using **first-fit allocation**.

| ID | Weapon | Slots | Damage | Stuns | Legendary |
|----|--------|-------|--------|-------|-----------|
| 1 | Solar Core | 10 | 95 | ✅ | ✅ |
| 2 | Lunar Blade | 10 | 90 | ✅ | ✅ |
| 3 | Iron Halberd | 7 | 55 | ✅ | ❌ |
| 4 | Thunderstaff | 6 | 50 | ✅ | ❌ |
| 5 | Frostbow | 6 | 48 | ❌ | ❌ |
| 6 | Obsidian Axe | 5 | 45 | ❌ | ❌ |
| 7 | Venom Dagger | 4 | 30 | ❌ | ❌ |
| 8 | Splinter Stick | 2 | 12 | ❌ | ❌ |
| 9 | Eclipse Relic | 8 | 85 | ✅ | ✅ (unlocked) |

**Eclipse Relic** is not available at game start. It unlocks after a random number (2–5) of enemy kills and is offered exactly once.

> A weapon swapped into inventory **cannot be used on the same turn** it was swapped in.

---

## Artifact & Deadlock System

Solar Core, Lunar Blade, and Eclipse Relic are tracked as **legendary artifacts** in a global registry inside `GameState`. Each artifact has an owner (free / hero / NPC).

The Arbiter's monitor thread watches for **circular waits** — if Hero A holds Artifact X and wants Y, while Hero B holds Y and wants X, the Arbiter forces a release and flashes a deadlock banner in the GUI for ~3 seconds.

---

## Special Mechanics

- **Stun** — Hitting an NPC with a stun weapon and leaving it alive freezes it for exactly 3 seconds via `SIGSTOP` to ASP; a `SIGALRM` in the Arbiter fires `SIGCONT` to resume.
- **Ultimate Ability** — Suspends all NPC activity for 10 seconds using the same `SIGSTOP`/`SIGALRM`/`SIGCONT` chain. A countdown banner displays in-game.
- **Attack Animation** — A weapon sprite flies from attacker tile to target tile (450ms) via an animation channel in shared memory; no pipes involved.
- **Weapon Drop** — When a hero kills an NPC that was holding a weapon, a pickup prompt appears. If the hero declines, the NPC retains the weapon.

---

## Project Structure

```
ChronoRift/
├── shared_data.h          ← Shared structs: GameState, Character, WeaponInfo, artifact registry
├── arbiter/
│   └── arbiter.cpp        ← Main process: shared memory setup, SFML renderer, scheduler, deadlock monitor
├── hip/
│   └── hip.cpp            ← Hero Input Process: player actions, inventory management, weapon logic
├── asp/
│   └── asp.cpp            ← Autonomous Strategy Process: NPC AI threads, signal handling
├── Data/
│   ├── font.otf           ← Custom font
│   ├── frontpage.jpg      ← Title screen background
│   ├── hero_0..3.png      ← Hero sprites
│   ├── enemy.png          ← Enemy sprite
│   ├── weapon_*.png       ← Weapon sprites (one per weapon)
│   ├── lets_fight.ogg     ← Battle music
│   └── shoot.mp3          ← Attack sound effect
├── Makefile               ← Builds all three binaries
├── Dockerfile             ← Ubuntu 22.04 container with SFML and build tools
└── requirements.txt       ← Extra apt packages for the Docker build
```

---

## Getting Started

### Prerequisites

**Linux only** (POSIX shared memory + signals).

```bash
sudo apt-get install libsfml-dev
```

### Build

```bash
make
```

This produces three binaries: `arbiter_app`, `hip_app`, `asp_app`.

### Run

Launch each binary in a **separate terminal**, in this order:

```bash
# Terminal 1 — start the game window and scheduler
./arbiter_app

# Terminal 2 — hero input (wait for the Arbiter window to appear first)
./hip_app

# Terminal 3 — NPC AI
./asp_app
```

### Docker

```bash
docker build -t chronorift .
docker run -it --rm -e DISPLAY=$DISPLAY -v /tmp/.X11-unix:/tmp/.X11-unix chronorift
# Inside container, run the three binaries in separate shell sessions
```

---

## Tech Stack

| Component | Technology |
|-----------|-----------|
| Language | C++17 |
| GUI & Audio | SFML 2 (Graphics, Window, Audio) |
| IPC | POSIX Shared Memory (`shm_open`, `mmap`) |
| Synchronization | `pthread_mutex_t` (process-shared) |
| Concurrency | `pthreads` (one thread per NPC in ASP) |
| Signals | `SIGSTOP`, `SIGCONT`, `SIGTERM`, `SIGALRM` |
| Build | GNU Make, g++ (C++17), `-pthread` |
| Container | Docker (Ubuntu 22.04) |

---

## Academic Context

| | |
|--|--|
| **Course** | Operating Systems — BS Computer Science |
| **University** | FAST-NUCES Islamabad |
| **Key concepts** | Shared memory, process synchronization, signals, pthreads, deadlock detection |
