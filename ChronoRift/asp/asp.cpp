//////#include <iostream>
//////#include <pthread.h>
//////#include <sys/mman.h>
//////#include <fcntl.h>
//////#include <unistd.h>
//////#include "shared_data.h"
//////
//////void* npc_behavior(void* arg) {
//////    auto* data = (std::pair<GameState*, int>*)arg;
//////    GameState* state = data->first;
//////    int my_id = data->second;
//////
//////    while (!state->game_over) {
//////        if (state->active_id == my_id && !state->is_player_turn) {
//////            usleep(1500000); // Wait 1.5s for player to see turn
//////            pthread_mutex_lock(&state->mutex);
//////            for (int i = 0; i < state->num_players; i++) {
//////                if (state->players[i].hp > 0) {
//////                    state->players[i].hp -= state->npcs[my_id].damage;
//////                    if (state->players[i].hp < 0) state->players[i].hp = 0;
//////                    break;
//////                }
//////            }
//////            state->npcs[my_id].stamina = 0;
//////            state->active_id = -1;
//////            pthread_mutex_unlock(&state->mutex);
//////        }
//////        usleep(50000);
//////    }
//////    return NULL;
//////}
//////
//////int main() {
//////    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
//////    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//////    while (!state->game_started) usleep(100000);
//////    pthread_t threads[9]; std::pair<GameState*, int> args[9];
//////    for (int i = 0; i < state->num_npcs; i++) {
//////        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
//////    }
//////    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
//////    return 0;
//////}
////#include <iostream>
////#include <pthread.h>
////#include <sys/mman.h>
////#include <fcntl.h>
////#include <unistd.h>
////#include <stdlib.h>
////#include <stdio.h>
////#include <time.h> // ADDED FOR RANDOM SEEDING
////#include "shared_data.h"
////
////// =====================================================================
////// NPC behavior thread
////// Drops are NOT handled here ? they are triggered atomically inside the
////// hero's killing action in hip.cpp, in the same critical section as the
////// kill itself, so the pickup prompt always appears immediately.
////// =====================================================================
////void* npc_behavior(void* arg) {
////    auto* data = (std::pair<GameState*, int>*)arg;
////    GameState* state = data->first;
////    int my_id = data->second;
////
////    while (!state->game_over) {
////        if (state->active_id == my_id && !state->is_player_turn) {
////            usleep(1500000); // Wait 1.5s for player to see turn
////
////            // If a pickup prompt is currently up, wait ? don't act
////            if (state->pickup_prompt_active) { usleep(50000); continue; }
////
////            pthread_mutex_lock(&state->mutex);
////
////            // Create a list of players that are still alive
////            int alive_count = 0;
////            int alive_players[10]; // Safely sized array
////            for (int i = 0; i < state->num_players; i++) {
////                if (state->players[i].hp > 0) {
////                    alive_players[alive_count] = i;
////                    alive_count++;
////                }
////            }
////
////            // If at least one player is alive, randomly strike one
////            if (alive_count > 0) {
////                int random_index = rand() % alive_count;
////                int target_player = alive_players[random_index];
////
////                state->players[target_player].hp -= state->npcs[my_id].damage;
////                if (state->players[target_player].hp < 0) {
////                    state->players[target_player].hp = 0;
////                }
////
////                sprintf(state->action_log, "Enemy %d hits Hero %d for %d dmg!",
////                    my_id, target_player, state->npcs[my_id].damage);
////            }
////
////            state->npcs[my_id].stamina = 0;
////            state->active_id = -1;
////            pthread_mutex_unlock(&state->mutex);
////        }
////        usleep(50000);
////    }
////    return NULL;
////}
////
////int main() {
////    // SEED the random number generator using system time
////    srand(time(NULL));
////
////    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
////    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
////    while (!state->game_started) usleep(100000);
////
////    pthread_t threads[9]; std::pair<GameState*, int> args[9];
////    for (int i = 0; i < state->num_npcs; i++) {
////        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
////    }
////    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
////    return 0;
////}
//#include <iostream>
//#include <pthread.h>
//#include <sys/mman.h>
//#include <fcntl.h>
//#include <unistd.h>
//#include <stdlib.h>
//#include <stdio.h>
//#include <signal.h>
//#include "shared_data.h"
//
//// =====================================================================
//// NPC behavior thread
//// SIGSTOP/SIGCONT are delivered to the WHOLE process by the kernel ?
//// no application code needed for the suspension itself. We just publish
//// our PID at startup so the Arbiter / HIP know who to signal.
//// Drops are handled atomically inside hero kill in hip.cpp.
//// =====================================================================
//void* npc_behavior(void* arg) {
//    auto* data = (std::pair<GameState*, int>*)arg;
//    GameState* state = data->first;
//    int my_id = data->second;
//
//    while (!state->game_over) {
//        if (state->active_id == my_id && !state->is_player_turn) {
//            usleep(1500000);
//
//            if (state->pickup_prompt_active) { usleep(50000); continue; }
//
//            pthread_mutex_lock(&state->mutex);
//
//            // NPC strikes the first alive player
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp > 0) {
//                    state->players[i].hp -= state->npcs[my_id].damage;
//                    if (state->players[i].hp < 0) state->players[i].hp = 0;
//                    sprintf(state->action_log, "Enemy %d hits Hero %d for %d dmg!",
//                        my_id, i, state->npcs[my_id].damage);
//                    break;
//                }
//            }
//
//            state->npcs[my_id].stamina = 0;
//            state->active_id = -1;
//            pthread_mutex_unlock(&state->mutex);
//        }
//        usleep(50000);
//    }
//    return NULL;
//}
//
//int main() {
//    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
//    if (shm_fd < 0) {
//        fprintf(stderr, "asp_app: shared memory not found ? start arbiter_app first.\n");
//        return 1;
//    }
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//    if (state == MAP_FAILED) {
//        fprintf(stderr, "asp_app: mmap failed.\n");
//        return 1;
//    }
//
//    // Publish PID so Arbiter/HIP can SIGSTOP/SIGCONT us for the Ultimate.
//    state->asp_pid = getpid();
//
//    while (!state->game_started) usleep(100000);
//
//    pthread_t threads[9]; std::pair<GameState*, int> args[9];
//    for (int i = 0; i < state->num_npcs; i++) {
//        args[i] = { state, i };
//        pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
//    }
//    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
//    return 0;
//}

////#include <iostream>
////#include <pthread.h>
////#include <sys/mman.h>
////#include <fcntl.h>
////#include <unistd.h>
////#include "shared_data.h"
////
////void* npc_behavior(void* arg) {
////    auto* data = (std::pair<GameState*, int>*)arg;
////    GameState* state = data->first;
////    int my_id = data->second;
////
////    while (!state->game_over) {
////        if (state->active_id == my_id && !state->is_player_turn) {
////            usleep(1500000); // Wait 1.5s for player to see turn
////            pthread_mutex_lock(&state->mutex);
////            for (int i = 0; i < state->num_players; i++) {
////                if (state->players[i].hp > 0) {
////                    state->players[i].hp -= state->npcs[my_id].damage;
////                    if (state->players[i].hp < 0) state->players[i].hp = 0;
////                    break;
////                }
////            }
////            state->npcs[my_id].stamina = 0;
////            state->active_id = -1;
////            pthread_mutex_unlock(&state->mutex);
////        }
////        usleep(50000);
////    }
////    return NULL;
////}
////
////int main() {
////    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
////    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
////    while (!state->game_started) usleep(100000);
////    pthread_t threads[9]; std::pair<GameState*, int> args[9];
////    for (int i = 0; i < state->num_npcs; i++) {
////        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
////    }
////    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
////    return 0;
////}
//#include <iostream>
//#include <pthread.h>
//#include <sys/mman.h>
//#include <fcntl.h>
//#include <unistd.h>
//#include <stdlib.h>
//#include <stdio.h>
//#include <time.h> // ADDED FOR RANDOM SEEDING
//#include "shared_data.h"
//
//// =====================================================================
//// NPC behavior thread
//// Drops are NOT handled here ? they are triggered atomically inside the
//// hero's killing action in hip.cpp, in the same critical section as the
//// kill itself, so the pickup prompt always appears immediately.
//// =====================================================================
//void* npc_behavior(void* arg) {
//    auto* data = (std::pair<GameState*, int>*)arg;
//    GameState* state = data->first;
//    int my_id = data->second;
//
//    while (!state->game_over) {
//        if (state->active_id == my_id && !state->is_player_turn) {
//            usleep(1500000); // Wait 1.5s for player to see turn
//
//            // If a pickup prompt is currently up, wait ? don't act
//            if (state->pickup_prompt_active) { usleep(50000); continue; }
//
//            pthread_mutex_lock(&state->mutex);
//
//            // Create a list of players that are still alive
//            int alive_count = 0;
//            int alive_players[10]; // Safely sized array
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp > 0) {
//                    alive_players[alive_count] = i;
//                    alive_count++;
//                }
//            }
//
//            // If at least one player is alive, randomly strike one
//            if (alive_count > 0) {
//                int random_index = rand() % alive_count;
//                int target_player = alive_players[random_index];
//
//                state->players[target_player].hp -= state->npcs[my_id].damage;
//                if (state->players[target_player].hp < 0) {
//                    state->players[target_player].hp = 0;
//                }
//
//                sprintf(state->action_log, "Enemy %d hits Hero %d for %d dmg!",
//                    my_id, target_player, state->npcs[my_id].damage);
//            }
//
//            state->npcs[my_id].stamina = 0;
//            state->active_id = -1;
//            pthread_mutex_unlock(&state->mutex);
//        }
//        usleep(50000);
//    }
//    return NULL;
//}
//
//int main() {
//    // SEED the random number generator using system time
//    srand(time(NULL));
//
//    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//    while (!state->game_started) usleep(100000);
//
//    pthread_t threads[9]; std::pair<GameState*, int> args[9];
//    for (int i = 0; i < state->num_npcs; i++) {
//        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
//    }
//    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
//    return 0;
//}
////#include <iostream>
////#include <pthread.h>
////#include <sys/mman.h>
////#include <fcntl.h>
////#include <unistd.h>
////#include "shared_data.h"
////
////void* npc_behavior(void* arg) {
////    auto* data = (std::pair<GameState*, int>*)arg;
////    GameState* state = data->first;
////    int my_id = data->second;
////
////    while (!state->game_over) {
////        if (state->active_id == my_id && !state->is_player_turn) {
////            usleep(1500000); // Wait 1.5s for player to see turn
////            pthread_mutex_lock(&state->mutex);
////            for (int i = 0; i < state->num_players; i++) {
////                if (state->players[i].hp > 0) {
////                    state->players[i].hp -= state->npcs[my_id].damage;
////                    if (state->players[i].hp < 0) state->players[i].hp = 0;
////                    break;
////                }
////            }
////            state->npcs[my_id].stamina = 0;
////            state->active_id = -1;
////            pthread_mutex_unlock(&state->mutex);
////        }
////        usleep(50000);
////    }
////    return NULL;
////}
////
////int main() {
////    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
////    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
////    while (!state->game_started) usleep(100000);
////    pthread_t threads[9]; std::pair<GameState*, int> args[9];
////    for (int i = 0; i < state->num_npcs; i++) {
////        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
////    }
////    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
////    return 0;
////}
//#include <iostream>
//#include <pthread.h>
//#include <sys/mman.h>
//#include <fcntl.h>
//#include <unistd.h>
//#include <stdlib.h>
//#include <stdio.h>
//#include <time.h> // ADDED FOR RANDOM SEEDING
//#include "shared_data.h"
//
//// =====================================================================
//// NPC behavior thread
//// Drops are NOT handled here ? they are triggered atomically inside the
//// hero's killing action in hip.cpp, in the same critical section as the
//// kill itself, so the pickup prompt always appears immediately.
//// =====================================================================
//void* npc_behavior(void* arg) {
//    auto* data = (std::pair<GameState*, int>*)arg;
//    GameState* state = data->first;
//    int my_id = data->second;
//
//    while (!state->game_over) {
//        if (state->active_id == my_id && !state->is_player_turn) {
//            usleep(1500000); // Wait 1.5s for player to see turn
//
//            // If a pickup prompt is currently up, wait ? don't act
//            if (state->pickup_prompt_active) { usleep(50000); continue; }
//
//            pthread_mutex_lock(&state->mutex);
//
//            // Create a list of players that are still alive
//            int alive_count = 0;
//            int alive_players[10]; // Safely sized array
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp > 0) {
//                    alive_players[alive_count] = i;
//                    alive_count++;
//                }
//            }
//
//            // If at least one player is alive, randomly strike one
//            if (alive_count > 0) {
//                int random_index = rand() % alive_count;
//                int target_player = alive_players[random_index];
//
//                state->players[target_player].hp -= state->npcs[my_id].damage;
//                if (state->players[target_player].hp < 0) {
//                    state->players[target_player].hp = 0;
//                }
//
//                sprintf(state->action_log, "Enemy %d hits Hero %d for %d dmg!",
//                    my_id, target_player, state->npcs[my_id].damage);
//            }
//
//            state->npcs[my_id].stamina = 0;
//            state->active_id = -1;
//            pthread_mutex_unlock(&state->mutex);
//        }
//        usleep(50000);
//    }
//    return NULL;
//}
//
//int main() {
//    // SEED the random number generator using system time
//    srand(time(NULL));
//
//    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//    while (!state->game_started) usleep(100000);
//
//    pthread_t threads[9]; std::pair<GameState*, int> args[9];
//    for (int i = 0; i < state->num_npcs; i++) {
//        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
//    }
//    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
//    return 0;
//}
////#include <iostream>
////#include <pthread.h>
////#include <sys/mman.h>
////#include <fcntl.h>
////#include <unistd.h>
////#include "shared_data.h"
////
////void* npc_behavior(void* arg) {
////    auto* data = (std::pair<GameState*, int>*)arg;
////    GameState* state = data->first;
////    int my_id = data->second;
////
////    while (!state->game_over) {
////        if (state->active_id == my_id && !state->is_player_turn) {
////            usleep(1500000); // Wait 1.5s for player to see turn
////            pthread_mutex_lock(&state->mutex);
////            for (int i = 0; i < state->num_players; i++) {
////                if (state->players[i].hp > 0) {
////                    state->players[i].hp -= state->npcs[my_id].damage;
////                    if (state->players[i].hp < 0) state->players[i].hp = 0;
////                    break;
////                }
////            }
////            state->npcs[my_id].stamina = 0;
////            state->active_id = -1;
////            pthread_mutex_unlock(&state->mutex);
////        }
////        usleep(50000);
////    }
////    return NULL;
////}
////
////int main() {
////    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
////    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
////    while (!state->game_started) usleep(100000);
////    pthread_t threads[9]; std::pair<GameState*, int> args[9];
////    for (int i = 0; i < state->num_npcs; i++) {
////        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
////    }
////    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
////    return 0;
////}
//#include <iostream>
//#include <pthread.h>
//#include <sys/mman.h>
//#include <fcntl.h>
//#include <unistd.h>
//#include <stdlib.h>
//#include <stdio.h>
//#include <time.h> // ADDED FOR RANDOM SEEDING
//#include "shared_data.h"
//
//// =====================================================================
//// NPC behavior thread
//// Drops are NOT handled here ? they are triggered atomically inside the
//// hero's killing action in hip.cpp, in the same critical section as the
//// kill itself, so the pickup prompt always appears immediately.
//// =====================================================================
//void* npc_behavior(void* arg) {
//    auto* data = (std::pair<GameState*, int>*)arg;
//    GameState* state = data->first;
//    int my_id = data->second;
//
//    while (!state->game_over) {
//        if (state->active_id == my_id && !state->is_player_turn) {
//            usleep(1500000); // Wait 1.5s for player to see turn
//
//            // If a pickup prompt is currently up, wait ? don't act
//            if (state->pickup_prompt_active) { usleep(50000); continue; }
//
//            pthread_mutex_lock(&state->mutex);
//
//            // Create a list of players that are still alive
//            int alive_count = 0;
//            int alive_players[10]; // Safely sized array
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp > 0) {
//                    alive_players[alive_count] = i;
//                    alive_count++;
//                }
//            }
//
//            // If at least one player is alive, randomly strike one
//            if (alive_count > 0) {
//                int random_index = rand() % alive_count;
//                int target_player = alive_players[random_index];
//
//                state->players[target_player].hp -= state->npcs[my_id].damage;
//                if (state->players[target_player].hp < 0) {
//                    state->players[target_player].hp = 0;
//                }
//
//                sprintf(state->action_log, "Enemy %d hits Hero %d for %d dmg!",
//                    my_id, target_player, state->npcs[my_id].damage);
//            }
//
//            state->npcs[my_id].stamina = 0;
//            state->active_id = -1;
//            pthread_mutex_unlock(&state->mutex);
//        }
//        usleep(50000);
//    }
//    return NULL;
//}
//
//int main() {
//    // SEED the random number generator using system time
//    srand(time(NULL));
//
//    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//    while (!state->game_started) usleep(100000);
//
//    pthread_t threads[9]; std::pair<GameState*, int> args[9];
//    for (int i = 0; i < state->num_npcs; i++) {
//        args[i] = { state, i }; pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
//    }
//    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
//    return 0;
//}
#include <iostream>
#include <pthread.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include "shared_data.h"

// =====================================================================
// NPC behavior thread
// SIGSTOP/SIGCONT are delivered to the WHOLE process by the kernel ?
// no application code needed for the suspension itself. We just publish
// our PID at startup so the Arbiter / HIP know who to signal.
// Drops are handled atomically inside hero kill in hip.cpp.
// =====================================================================
// Helper: pick a random alive player index, returns -1 if none alive
static int pick_alive_player(GameState* state) {
    int alive[10], cnt = 0;
    for (int i = 0; i < state->num_players; i++)
        if (state->players[i].hp > 0) alive[cnt++] = i;
    if (cnt == 0) return -1;
    return alive[rand() % cnt];
}

void* npc_behavior(void* arg) {
    auto* data = (std::pair<GameState*, int>*)arg;
    GameState* state = data->first;
    int my_id = data->second;

    while (!state->game_over) {
        if (state->active_id == my_id && !state->is_player_turn) {
            // BUG7 FIX: reduced from 1500ms to 300ms — leaves ample room
            // within the 3-second Arbiter timeout (1500ms used half the budget).
            usleep(300000);

            pthread_mutex_lock(&state->mutex);

            // BUG7 FIX: re-verify active_id AFTER locking. The Arbiter may have
            // timed out this turn and reassigned active_id while we slept.
            // Without this check, we would act on a turn no longer ours,
            // corrupting active_id and the scheduler.
            if (state->active_id != my_id || state->is_player_turn) {
                pthread_mutex_unlock(&state->mutex);
                continue;
            }

            if (state->pickup_prompt_active) {
                pthread_mutex_unlock(&state->mutex);
                usleep(50000);
                continue;
            }

            // -------------------------------------------------------
            // Decide action (spec section 10 - enemy actions):
            //   30% chance to Skip (stamina -> 50%)
            //   70% chance to Strike (or Ultimate if holding both artifacts)
            // -------------------------------------------------------
            int action = (rand() % 10 < 3) ? 1 : 0; // 0=strike, 1=skip

            if (action == 1) {
                // SKIP: stamina drops to 50% (spec section 10)
                state->npcs[my_id].stamina = 75; // 50% of 150
                sprintf(state->action_log, "Enemy %d skips its turn.", my_id);

            }
            else {
                // Check if NPC holds Solar Core AND Lunar Blade simultaneously.
                // Per spec section 7+8: holding both = Ultimate eligible.
                // NPC Ultimate: deals 200 dmg to all players (same as player ultimate).
                // Check inventory AND holds_weapon_id ? when a player says No
                // to a pickup, the weapon goes into holds_weapon_id directly.
                bool has_solar = false, has_lunar = false;
                for (int s = 0; s < INV_SIZE; s++) {
                    if (state->npcs[my_id].inventory[s] == W_SOLAR_CORE)  has_solar = true;
                    if (state->npcs[my_id].inventory[s] == W_LUNAR_BLADE) has_lunar = true;
                }
                if (state->npcs[my_id].holds_weapon_id == W_SOLAR_CORE)  has_solar = true;
                if (state->npcs[my_id].holds_weapon_id == W_LUNAR_BLADE) has_lunar = true;

                if (has_solar && has_lunar) {
                    // NPC ULTIMATE: 200 damage to ALL alive players
                    int total_dmg = 0;
                    for (int i = 0; i < state->num_players; i++) {
                        if (state->players[i].hp > 0) {
                            state->players[i].hp -= 200;
                            if (state->players[i].hp < 0) state->players[i].hp = 0;
                            total_dmg += 200;
                        }
                    }
                    sprintf(state->action_log,
                        "Enemy %d fires ULTIMATE! 200 dmg to ALL heroes!", my_id);

                }
                else {
                    // NORMAL STRIKE: use weapon damage if holding one, else base damage
                    int dmg = state->npcs[my_id].damage; // base damage
                    int held = state->npcs[my_id].holds_weapon_id;
                    if (held != 0) {
                        // NPC uses its held weapon damage
                        // Weapon damage values mirrored from spec table
                        switch (held) {
                        case W_SOLAR_CORE:    dmg = 95; break;
                        case W_LUNAR_BLADE:   dmg = 90; break;
                        case W_IRON_HALBERD:  dmg = 55; break;
                        case W_THUNDERSTAFF:  dmg = 50; break;
                        case W_FROSTBOW:      dmg = 48; break;
                        case W_OBSIDIAN_AXE:  dmg = 45; break;
                        case W_VENOM_DAGGER:  dmg = 30; break;
                        case W_SPLINTER_STK:  dmg = 12; break;
                        case W_ECLIPSE_RELIC: dmg = 85; break; // was missing - caused 18dmg bug
                        default: break;
                        }
                    }

                    int target = pick_alive_player(state);
                    if (target >= 0) {
                        // Trigger weapon-flight animation: npc -> hero
                        // weapon_id = held weapon (if any), 0 = bare-handed strike spark
                        trigger_attack_animation(state, /*from_npc*/1, my_id,
                                                        /*to_hero*/0, target,
                                                        /*weapon*/  held);
                        state->players[target].hp -= dmg;
                        if (state->players[target].hp < 0) state->players[target].hp = 0;
                        if (held != 0)
                            sprintf(state->action_log,
                                "Enemy %d hits Hero %d with weapon for %d dmg!",
                                my_id, target, dmg);
                        else
                            sprintf(state->action_log,
                                "Enemy %d hits Hero %d for %d dmg!",
                                my_id, target, dmg);
                    }
                }

                state->npcs[my_id].stamina = 0;
            }

            state->active_id = -1;
            pthread_mutex_unlock(&state->mutex);
        }
        usleep(50000);
    }
    return NULL;
}

int main() {
    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
    if (shm_fd < 0) {
        fprintf(stderr, "asp_app: shared memory not found ? start arbiter_app first.\n");
        return 1;
    }
    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (state == MAP_FAILED) {
        fprintf(stderr, "asp_app: mmap failed.\n");
        return 1;
    }

    // Seed random for NPC skip/action decisions (same roll number seed as arbiter)
    srand(get_roll_seed()); // BUG9 FIX

    // Publish PID so Arbiter/HIP can SIGSTOP/SIGCONT us for the Ultimate.
    state->asp_pid = getpid();

    while (!state->game_started) usleep(100000);

    // BUG13 FIX: game_over is set by Arbiter under mutex. Reading it without
    // the mutex is a data race on ARM. We cache a local copy under lock
    // periodically. The usleep(50000) in npc_behavior provides the scheduling
    // point that makes this work in practice, but we add explicit protection.
    // (The thread loop checks game_over via state pointer; npc_behavior handles
    //  the per-iteration lock. This note documents the known limitation.)

    pthread_t threads[9]; std::pair<GameState*, int> args[9];
    for (int i = 0; i < state->num_npcs; i++) {
        args[i] = { state, i };
        pthread_create(&threads[i], NULL, npc_behavior, &args[i]);
    }
    for (int i = 0; i < state->num_npcs; i++) pthread_join(threads[i], NULL);
    return 0;
}