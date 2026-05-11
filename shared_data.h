////#ifndef SHARED_DATA_H
////#define SHARED_DATA_H
////#include <pthread.h>
////#include <signal.h>
////#include <unistd.h>
////
////struct Character {
////    int id;
////    int hp, max_hp, damage, speed, stamina, max_stamina;
////    bool is_alive;
////
////    // --- INVENTORY SYSTEM ---
////    int inventory[20];       // -1 = Empty, otherwise = Weapon ID
////    int storage[50];         // Long Term Storage (The Closet)
////    int storage_count;
////    bool weapon_usable[20];  // False if swapped in this turn (Cooldown)
////};
////
////struct GameState {
////    pthread_mutex_t mutex;
////    bool game_started;
////    int num_players;
////    char player_name[50];
////    Character players[4];
////    Character npcs[9];
////    int num_npcs;
////    int active_id;
////    bool is_player_turn;
////    int menu_selection;
////    int target_id;
////    bool is_targeting;
////    bool action_ready;
////    pid_t arbiter_pid;
////    int kill_count;
////    char action_log[100];
////    bool game_over;
////
////    // --- DROP SYSTEM ---
////    int dropped_weapon_id;   // -1 if nothing on ground
////    bool waiting_for_pickup; // Pauses game to ask "Pick it up?"
////};
////
////// Fixed Weapon Table (IDs 0-7)
////struct Weapon {
////    const char* name;
////    int slots;
////    int damage;
////    bool stuns;
////};
////
////const Weapon weapon_table[] = {
////    {"Solar Core", 10, 95, true},   // ID 0
////    {"Lunar Blade", 10, 90, true},  // ID 1
////    {"Iron Halberd", 7, 55, true},  // ID 2
////    {"Thunderstaff", 6, 50, true},  // ID 3
////    {"Frostbow", 6, 48, false},     // ID 4
////    {"Obsidian Axe", 5, 45, false}, // ID 5
////    {"Venom Dagger", 4, 30, false}, // ID 6
////    {"Splinter Stick", 2, 12, false}// ID 7
////};
////
////#endif
////
////#ifndef SHARED_DATA_H
////#define SHARED_DATA_H
////
////#include <pthread.h>
////#include <signal.h>
////#include <unistd.h>
////#include <iostream>
////
////// =====================================================================
////// WEAPON SYSTEM (per Chrono Rift spec section 6 + 10)
////// 8 fixed weapons. Slot size = contiguous slots needed in 20-slot bag.
////// Weapon ID 0 = empty/free slot. IDs 1..8 = weapons below.
////// =====================================================================
////#define NUM_WEAPONS 9      // index 0 = none, 1..8 = real weapons
////#define INV_SIZE 20        // primary inventory: 20 slots per hero
////#define STORAGE_SIZE 40    // long-term storage cap per hero (spec says infinite, 40 is safe)
////
////struct WeaponInfo {
////    int  id;
////    char name[20];
////    int  slot_size;
////    int  damage;
////    bool stuns;        // Solar Core, Lunar Blade, Iron Halberd, Thunderstaff, Eclipse Relic
////    bool legendary;    // Solar Core, Lunar Blade (Eclipse Relic also legendary at runtime)
////};
////
////// Weapon ID constants (matches table in spec section 10)
////#define W_NONE          0
////#define W_SOLAR_CORE    1
////#define W_LUNAR_BLADE   2
////#define W_IRON_HALBERD  3
////#define W_THUNDERSTAFF  4
////#define W_FROSTBOW      5
////#define W_OBSIDIAN_AXE  6
////#define W_VENOM_DAGGER  7
////#define W_SPLINTER_STK  8
////
////struct Character {
////    int id;
////    int hp, max_hp;
////    int damage, speed, stamina, max_stamina;
////    bool is_alive;
////
////    // ----- INVENTORY (per spec section 6) -----
////    // inventory[i] = 0 if free, else weapon ID occupying that slot.
////    // A weapon of slot_size N occupies N contiguous slots, all marked with its ID.
////    int inventory[INV_SIZE];
////
////    // Long-term storage (spec: separate list per hero, infinite capacity)
////    int storage[STORAGE_SIZE];
////    int storage_count;
////
////    // weapon_usable[i] = false if weapon at slot i was just swapped in this turn
////    // (spec: swapped-in weapons cannot be used the same turn).
////    // We track per slot since the same weapon ID may appear multiple times.
////    bool weapon_usable[INV_SIZE];
////};
////
////struct GameState {
////    pthread_mutex_t mutex;
////    bool game_started;
////    int num_players;
////    char player_name[50];
////
////    Character players[4];
////    Character npcs[9];
////    int num_npcs;
////
////    int active_id;
////    bool is_player_turn;
////    int menu_selection;
////    int target_id;
////    bool is_targeting;
////    bool action_triggered;
////    char action_log[100];
////    bool game_over;
////
////    // FIX 2: Store Arbiter PID so HIP can send SIGTERM on Quit
////    pid_t arbiter_pid;
////
////    // FIX 3: Track total enemy kills for win condition (need 10 to win)
////    int kill_count;
////
////    // ===== INVENTORY UI / FLOW STATE =====
////    // Pickup prompt: when an enemy drops a weapon, ask the active hero to pick up
////    bool pickup_prompt_active;
////    int  pickup_weapon_id;       // weapon ID waiting to be picked up
////    int  pickup_hero_id;         // which hero gets the prompt
////    int  pickup_choice;          // 0 = Yes, 1 = No
////
////    // USE WEAPON sub-menu: pick which weapon in inventory to use
////    bool use_weapon_menu_active;
////    int  use_weapon_selection;   // index into a packed list of unique weapon slots
////
////    // SWAP IN sub-menu: pick a weapon from storage to bring back
////    bool swap_in_menu_active;
////    int  swap_in_selection;      // index into storage[]
////
////    // SHOW STORAGE: read-only peek at current hero's long-term storage.
////    // Does NOT cost a turn. Just opens an info panel; ESC closes it.
////    bool show_storage_view_active;
////};
////
////// =====================================================================
////// GLOBAL WEAPON TABLE (read-only after init; safe to share by value)
////// Defined inline so every TU gets one copy without a separate .cpp file.
////// =====================================================================
////inline const WeaponInfo& get_weapon(int id) {
////    static const WeaponInfo TABLE[NUM_WEAPONS] = {
////        {0, "None",          0,  0,  false, false},
////        {1, "Solar Core",    10, 95, true,  true },
////        {2, "Lunar Blade",   10, 90, true,  true },
////        {3, "Iron Halberd",  7,  55, true,  false},
////        {4, "Thunderstaff",  6,  50, true,  false},
////        {5, "Frostbow",      6,  48, false, false},
////        {6, "Obsidian Axe",  5,  45, false, false},
////        {7, "Venom Dagger",  4,  30, false, false},
////        {8, "Splinter Stick",2,  12, false, false},
////    };
////    if (id < 0 || id >= NUM_WEAPONS) return TABLE[0];
////    return TABLE[id];
////}
////
////#endif
//#ifndef SHARED_DATA_H
//#define SHARED_DATA_H
//
//#include <pthread.h>
//#include <signal.h>
//#include <unistd.h>
//#include <iostream>
//#include <time.h>
//
//// =====================================================================
//// WEAPON SYSTEM (per Chrono Rift spec section 6 + 10)
//// IDs 1..8 = the fixed table from the spec.
//// ID 9 = Eclipse Relic ? the surprise weapon (spec section 7).
////        It does NOT exist at game start; it's introduced at runtime
////        after a random number (2..5) of enemy kills.
//// =====================================================================
//#define NUM_WEAPONS 10     // index 0=none, 1..8=fixed weapons, 9=Eclipse Relic
//#define INV_SIZE 20
//#define STORAGE_SIZE 40
//
//struct WeaponInfo {
//    int  id;
//    char name[20];
//    int  slot_size;
//    int  damage;
//    bool stuns;        // Solar Core, Lunar Blade, Iron Halberd, Thunderstaff, Eclipse Relic
//    bool legendary;    // Solar Core, Lunar Blade, Eclipse Relic (after unlock)
//};
//
//#define W_NONE          0
//#define W_SOLAR_CORE    1
//#define W_LUNAR_BLADE   2
//#define W_IRON_HALBERD  3
//#define W_THUNDERSTAFF  4
//#define W_FROSTBOW      5
//#define W_OBSIDIAN_AXE  6
//#define W_VENOM_DAGGER  7
//#define W_SPLINTER_STK  8
//#define W_ECLIPSE_RELIC 9   // surprise weapon (spec section 7)
//
//// Helpers used by all three processes
//// Roll-number seed (spec: use your roll number as the RNG seed).
// At runtime, set env var ROLL_NUMBER to override the default.
// Example: ROLL_NUMBER=240584 ./arbiter_app
// This satisfies "personalized roll number seed" requirement.
inline unsigned int get_roll_seed() {
    const char* env = getenv("ROLL_NUMBER");
    if (env) return (unsigned int)atoi(env);
    return 240584u; // default: your roll number
}

// Explicit Solar+Lunar slot constraint (spec section 10):
// "A character holding both simultaneously has no remaining inventory space."
// This guard prevents any third weapon being added when both are held.
//inline bool inventory_has_solar_and_lunar(const struct Character& c) {
//    bool has_solar = false, has_lunar = false;
//    for (int i = 0; i < 20; i++) { // INV_SIZE = 20
//        if (c.inventory[i] == 1) has_solar = true; // W_SOLAR_CORE
//        if (c.inventory[i] == 2) has_lunar = true; // W_LUNAR_BLADE
//    }
//    return has_solar && has_lunar;
//}
//
//inline bool is_legendary_id(int wid) {
//    return wid == W_SOLAR_CORE || wid == W_LUNAR_BLADE || wid == W_ECLIPSE_RELIC;
//}
//
//struct Character {
//    int id;
//    int hp, max_hp;
//    int damage, speed, stamina, max_stamina;
//    bool is_alive;
//
//    int  inventory[INV_SIZE];
//    int  storage[STORAGE_SIZE];
//    int  storage_count;
//    bool weapon_usable[INV_SIZE];
//
//    // ===== NPC weapon-holding flag =====
//    // Spec note: "if dead enemy was holding a weapon, it does NOT drop".
//    // Also used to render the red/green dot. For NPCs, this is the weapon
//    // they grabbed when a hero declined a pickup; for heroes it's unused
//    // (heroes track via inventory[] directly).
//    int  holds_weapon_id;
//
//    // ===== Deadlock-detection wait state =====
//    // wants_artifact_id != 0 means this character is waiting for the named
//    // legendary artifact. The Arbiter monitors (holds, wants) to detect
//    // circular waits. Spec section 7.
//    int  wants_artifact_id;
//};
//
//// =====================================================================
//// ARTIFACT REGISTRY (spec section 7)
//// Three legendaries: Solar Core, Lunar Blade, Eclipse Relic.
//// owner_kind:  0 = free (in the world), 1 = held by a HERO, 2 = held by an NPC
//// owner_id  :  index into players[] or npcs[] when owned
//// We index this array by ARTIFACT_INDEX (below), NOT by weapon ID.
//// =====================================================================
//#define NUM_ARTIFACTS 3
//#define ART_IDX_SOLAR   0
//#define ART_IDX_LUNAR   1
//#define ART_IDX_ECLIPSE 2
//
//inline int artifact_index_for_weapon(int wid) {
//    if (wid == W_SOLAR_CORE)    return ART_IDX_SOLAR;
//    if (wid == W_LUNAR_BLADE)   return ART_IDX_LUNAR;
//    if (wid == W_ECLIPSE_RELIC) return ART_IDX_ECLIPSE;
//    return -1;
//}
//inline int weapon_for_artifact_index(int idx) {
//    switch (idx) {
//    case ART_IDX_SOLAR:   return W_SOLAR_CORE;
//    case ART_IDX_LUNAR:   return W_LUNAR_BLADE;
//    case ART_IDX_ECLIPSE: return W_ECLIPSE_RELIC;
//    }
//    return W_NONE;
//}
//
//struct GameState {
//    pthread_mutex_t mutex;
//    bool game_started;
//    int num_players;
//    char player_name[50];
//
//    Character players[4];
//    Character npcs[9];
//    int num_npcs;
//
//    int active_id;
//    bool is_player_turn;
//    int menu_selection;
//    int target_id;
//    bool is_targeting;
//    bool action_triggered;
//    char action_log[100];
//    bool game_over;
//
//    pid_t arbiter_pid;
//    pid_t asp_pid;            // ASP must publish its PID so Arbiter can SIGSTOP/SIGCONT it
//
//    int kill_count;
//
//    // ===== INVENTORY UI / FLOW STATE =====
//    bool pickup_prompt_active;
//    int  pickup_weapon_id;
//    int  pickup_hero_id;
//    int  pickup_choice;
//
//    bool use_weapon_menu_active;
//    int  use_weapon_selection;
//
//    bool swap_in_menu_active;
//    int  swap_in_selection;
//
//    bool show_storage_view_active;
//
//    // ===== ARTIFACT REGISTRY (spec section 7) =====
//    // owner_kind[i] = 0 free, 1 hero, 2 npc
//    // owner_id[i]   = index of owner (only meaningful when kind != 0)
//    int artifact_owner_kind[NUM_ARTIFACTS];
//    int artifact_owner_id[NUM_ARTIFACTS];
//
//    // ===== ECLIPSE RELIC UNLOCK (spec section 7 + Layman doc) =====
//    // Eclipse Relic appears after `eclipse_unlock_at_kill` enemy kills.
//    // Once unlocked, the next character on the battlefield gets a chance
//    // to grab it (we route the pickup prompt to the active hero).
//    int  eclipse_unlock_at_kill;   // random 2..5, set at game start
//    bool eclipse_unlocked;         // set true when offered for the first time
//    bool eclipse_offered;          // ensures the offer happens exactly once
//
//    // ===== ULTIMATE ABILITY (spec section 8) =====
//    // The 10-second NPC suspension is achieved with SIGNALS ONLY:
//    // hip sends SIGSTOP to ASP, schedules SIGALRM in arbiter; on alarm
//    // arbiter sends SIGCONT to ASP. No flags are used to coordinate.
//    // The fields below are for the GUI banner / countdown only.
//    bool   ultimate_active;
//    time_t ultimate_started_at;
//    int    ultimate_duration;       // = 10 (seconds)
//
//    // ===== DEADLOCK MONITOR (spec section 7 ? circular-wait detection) =====
//    // Set by the Arbiter's monitor thread when it forces a release.
//    // Used by the GUI to flash a banner for ~3 seconds.
//    bool   deadlock_banner_active;
//    time_t deadlock_banner_until;
//    char   deadlock_message[120];
//
//    // ===== GAME TIMER =====
//    time_t game_start_time;        // set when battle begins
//};
//
//// =====================================================================
//// GLOBAL WEAPON TABLE
//// =====================================================================
//inline const WeaponInfo& get_weapon(int id) {
//    static const WeaponInfo TABLE[NUM_WEAPONS] = {
//        {0, "None",          0,  0,   false, false},
//        {1, "Solar Core",    10, 95,  true,  true },
//        {2, "Lunar Blade",   10, 90,  true,  true },
//        {3, "Iron Halberd",  7,  55,  true,  false},
//        {4, "Thunderstaff",  6,  50,  true,  false},
//        {5, "Frostbow",      6,  48,  false, false},
//        {6, "Obsidian Axe",  5,  45,  false, false},
//        {7, "Venom Dagger",  4,  30,  false, false},
//        {8, "Splinter Stick",2,  12,  false, false},
//        {9, "Eclipse Relic", 8,  85,  true,  true }, // surprise legendary
//    };
//    if (id < 0 || id >= NUM_WEAPONS) return TABLE[0];
//    return TABLE[id];
//}
//
//#endif




#ifndef SHARED_DATA_H
#define SHARED_DATA_H

#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <iostream>
#include <time.h>

// =====================================================================
// WEAPON SYSTEM (per Chrono Rift spec section 6 + 10)
// IDs 1..8 = the fixed table from the spec.
// ID 9 = Eclipse Relic ? the surprise weapon (spec section 7).
//        It does NOT exist at game start; it's introduced at runtime
//        after a random number (2..5) of enemy kills.
// =====================================================================
#define NUM_WEAPONS 10     // index 0=none, 1..8=fixed weapons, 9=Eclipse Relic
#define INV_SIZE 20
#define STORAGE_SIZE 40

struct WeaponInfo {
    int  id;
    char name[20];
    int  slot_size;
    int  damage;
    bool stuns;        // Solar Core, Lunar Blade, Iron Halberd, Thunderstaff, Eclipse Relic
    bool legendary;    // Solar Core, Lunar Blade, Eclipse Relic (after unlock)
};

#define W_NONE          0
#define W_SOLAR_CORE    1
#define W_LUNAR_BLADE   2
#define W_IRON_HALBERD  3
#define W_THUNDERSTAFF  4
#define W_FROSTBOW      5
#define W_OBSIDIAN_AXE  6
#define W_VENOM_DAGGER  7
#define W_SPLINTER_STK  8
#define W_ECLIPSE_RELIC 9   // surprise weapon (spec section 7)

// Helpers used by all three processes
inline bool is_legendary_id(int wid) {
    return wid == W_SOLAR_CORE || wid == W_LUNAR_BLADE || wid == W_ECLIPSE_RELIC;
}

struct Character {
    int id;
    int hp, max_hp;
    int damage, speed, stamina, max_stamina;
    int arrival_time;   // precomputed: MAX_STAMINA/speed (spec section 3)
    bool is_alive;

    int  inventory[INV_SIZE];
    int  storage[STORAGE_SIZE];
    int  storage_count;
    bool weapon_usable[INV_SIZE];

    // ===== NPC weapon-holding flag =====
    // Spec note: "if dead enemy was holding a weapon, it does NOT drop".
    // Also used to render the red/green dot. For NPCs, this is the weapon
    // they grabbed when a hero declined a pickup; for heroes it's unused
    // (heroes track via inventory[] directly).
    int  holds_weapon_id;

    // ===== Deadlock-detection wait state =====
    // wants_artifact_id != 0 means this character is waiting for the named
    // legendary artifact. The Arbiter monitors (holds, wants) to detect
    // circular waits. Spec section 7.
    int  wants_artifact_id;
};

// inventory_has_solar_and_lunar: defined AFTER Character struct (requires complete type)
inline bool inventory_has_solar_and_lunar(const Character& c) {
    bool has_solar = false, has_lunar = false;
    for (int i = 0; i < INV_SIZE; i++) {
        if (c.inventory[i] == W_SOLAR_CORE)  has_solar = true;
        if (c.inventory[i] == W_LUNAR_BLADE) has_lunar = true;
    }
    return has_solar && has_lunar;
}

// =====================================================================
// ARTIFACT REGISTRY (spec section 7)
// Three legendaries: Solar Core, Lunar Blade, Eclipse Relic.
// owner_kind:  0 = free (in the world), 1 = held by a HERO, 2 = held by an NPC
// owner_id  :  index into players[] or npcs[] when owned
// We index this array by ARTIFACT_INDEX (below), NOT by weapon ID.
// =====================================================================
#define NUM_ARTIFACTS 3
#define ART_IDX_SOLAR   0
#define ART_IDX_LUNAR   1
#define ART_IDX_ECLIPSE 2

inline int artifact_index_for_weapon(int wid) {
    if (wid == W_SOLAR_CORE)    return ART_IDX_SOLAR;
    if (wid == W_LUNAR_BLADE)   return ART_IDX_LUNAR;
    if (wid == W_ECLIPSE_RELIC) return ART_IDX_ECLIPSE;
    return -1;
}
inline int weapon_for_artifact_index(int idx) {
    switch (idx) {
    case ART_IDX_SOLAR:   return W_SOLAR_CORE;
    case ART_IDX_LUNAR:   return W_LUNAR_BLADE;
    case ART_IDX_ECLIPSE: return W_ECLIPSE_RELIC;
    }
    return W_NONE;
}

struct GameState {
    pthread_mutex_t mutex;
    bool game_started;
    int num_players;
    char player_name[50];
    char player2_name[50];   // second player name (multiplayer only)
    int  game_mode;          // 0 = solo (1-4 vs NPCs), 1 = multiplayer (2 vs NPCs)
    bool is_multiplayer;     // convenience alias: game_mode == 1
    char player_names[4][50]; // per-player name array indexed by player id

    Character players[4];
    Character npcs[9];
    int num_npcs;

    int active_id;
    bool is_player_turn;
    int menu_selection;
    int target_id;
    bool is_targeting;
    bool action_triggered;
    char action_log[100];
    bool game_over;

    pid_t arbiter_pid;
    pid_t asp_pid;            // ASP must publish its PID so Arbiter can SIGSTOP/SIGCONT it

    int kill_count;

    // ===== INVENTORY UI / FLOW STATE =====
    bool pickup_prompt_active;
    int  pickup_weapon_id;
    int  pickup_hero_id;
    int  pickup_choice;

    bool use_weapon_menu_active;
    int  use_weapon_selection;

    bool swap_in_menu_active;
    int  swap_in_selection;

    bool show_storage_view_active;

    // ===== ARTIFACT REGISTRY (spec section 7) =====
    // owner_kind[i] = 0 free, 1 hero, 2 npc
    // owner_id[i]   = index of owner (only meaningful when kind != 0)
    int artifact_owner_kind[NUM_ARTIFACTS];
    int artifact_owner_id[NUM_ARTIFACTS];

    // ===== ECLIPSE RELIC UNLOCK (spec section 7 + Layman doc) =====
    // Eclipse Relic appears after `eclipse_unlock_at_kill` enemy kills.
    // Once unlocked, the next character on the battlefield gets a chance
    // to grab it (we route the pickup prompt to the active hero).
    int  eclipse_unlock_at_kill;   // random 2..5, set at game start
    bool eclipse_unlocked;         // set true when offered for the first time
    bool eclipse_offered;          // ensures the offer happens exactly once

    // ===== ULTIMATE ABILITY (spec section 8) =====
    // The 10-second NPC suspension is achieved with SIGNALS ONLY:
    // hip sends SIGSTOP to ASP, schedules SIGALRM in arbiter; on alarm
    // arbiter sends SIGCONT to ASP. No flags are used to coordinate.
    // The fields below are for the GUI banner / countdown only.
    bool   ultimate_active;
    time_t ultimate_started_at;
    int    ultimate_duration;       // = 10 (seconds)

    // ===== DEADLOCK MONITOR (spec section 7 ? circular-wait detection) =====
    // Set by the Arbiter's monitor thread when it forces a release.
    // Used by the GUI to flash a banner for ~3 seconds.
    bool   deadlock_banner_active;
    time_t deadlock_banner_until;
    char   deadlock_message[120];

    // ===== GAME TIMER =====
    time_t game_start_time;        // set when battle begins

    // ===== STUN STATE (spec section 5) =====
    // When a hero hits a living NPC with a stun weapon (stuns=true),
    // and the NPC survives, the NPC is stunned for exactly 3 seconds.
    // Stun is delivered via SIGSTOP to ASP; after 3s a SIGALRM fires
    // in the Arbiter which sends SIGCONT to ASP to resume.
    // These fields track which NPC is currently stunned so the GUI
    // can show a "STUNNED" banner on that enemy's card.
    bool   stun_active;            // true while an NPC is stunned
    int    stun_target_npc;        // index into npcs[] that is stunned
    time_t stun_started_at;        // wall-clock when stun began
    int    stun_duration;          // always 3 (seconds), stored for GUI countdown

    // hip_pid: HIP publishes its PID so the Arbiter can send stun-related
    // signals back if needed. Not strictly required for stun (arbiter handles
    // the SIGALRM resume itself) but useful for future extensions.
    pid_t  hip_pid;

    // Wave respawn guard: prevents the wave-spawn block firing every render frame
    bool wave_respawn_pending;
    int  first_wave_npcs;   // size of wave 1; wave 2 = 10 - first_wave_npcs

    // NPC turn timeout (spec section 8):
    // If ASP does not submit a move within 3 seconds, Arbiter assumes Skip.
    time_t npc_turn_started_at;   // wall-clock set when NPC turn begins

    // =====================================================================
    // ATTACK ANIMATION CHANNEL  (shared-memory, no pipes; spec section 9)
    // ---------------------------------------------------------------------
    // HIP (hero attack) and ASP (NPC attack) push a one-shot animation
    // request here. The Arbiter's main render thread polls this each frame
    // (via the render snapshot) and draws the weapon sprite flying from
    // the attacker tile to the target tile, then clears the request.
    //
    // anim_active     : true while a weapon is in-flight (read by renderer)
    // anim_weapon_id  : which weapon sprite to fly; 0 = generic punch effect
    // anim_from_kind  : 0 = hero attacker, 1 = npc attacker
    // anim_from_id    : index into players[] or npcs[]
    // anim_to_kind    : 0 = hero target, 1 = npc target
    // anim_to_id      : index into players[] or npcs[]
    // anim_started_ms : wall-clock ms when the animation began
    // anim_duration_ms: how long the projectile travels (typically 450ms)
    // anim_is_hit     : true if it lands (false reserved for misses; unused
    //                   today but kept for future expansion)
    // =====================================================================
    bool   anim_active;
    int    anim_weapon_id;
    int    anim_from_kind;
    int    anim_from_id;
    int    anim_to_kind;
    int    anim_to_id;
    long   anim_started_ms;
    int    anim_duration_ms;
    bool   anim_is_hit;
};

// Needs GameState fully defined, so lives after the struct.
inline void registry_set_free(GameState* state, int wid) {
    int idx = artifact_index_for_weapon(wid);
    if (idx < 0) return;
    state->artifact_owner_kind[idx] = 0;
    state->artifact_owner_id[idx] = -1;
}

// =====================================================================
// ATTACK ANIMATION HELPER
// Called from HIP (hero attacks NPC) and ASP (NPC attacks hero).
// CALLER MUST ALREADY HOLD state->mutex.
// weapon_id == 0 means "fist / basic strike" - renderer will draw a
// small generic projectile (no weapon sprite) for this case.
// =====================================================================
inline long now_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (long)ts.tv_sec * 1000L + (long)(ts.tv_nsec / 1000000L);
}

inline void trigger_attack_animation(GameState* state,
                                     int from_kind, int from_id,
                                     int to_kind,   int to_id,
                                     int weapon_id)
{
    state->anim_active      = true;
    state->anim_weapon_id   = weapon_id;
    state->anim_from_kind   = from_kind;
    state->anim_from_id     = from_id;
    state->anim_to_kind     = to_kind;
    state->anim_to_id       = to_id;
    state->anim_started_ms  = now_ms();
    state->anim_duration_ms = 450;   // ~half a second flight
    state->anim_is_hit      = true;
}

// =====================================================================
// GLOBAL WEAPON TABLE
// =====================================================================
inline const WeaponInfo& get_weapon(int id) {
    static const WeaponInfo TABLE[NUM_WEAPONS] = {
        {0, "None",          0,  0,   false, false},
        {1, "Solar Core",    10, 95,  true,  true },
        {2, "Lunar Blade",   10, 90,  true,  true },
        {3, "Iron Halberd",  7,  55,  true,  false},
        {4, "Thunderstaff",  6,  50,  true,  false},
        {5, "Frostbow",      6,  48,  false, false},
        {6, "Obsidian Axe",  5,  45,  false, false},
        {7, "Venom Dagger",  4,  30,  false, false},
        {8, "Splinter Stick",2,  12,  false, false},
        {9, "Eclipse Relic", 8,  85,  true,  true }, // surprise legendary
    };
    if (id < 0 || id >= NUM_WEAPONS) return TABLE[0];
    return TABLE[id];
}

#endif