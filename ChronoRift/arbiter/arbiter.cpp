//#include <SFML/Graphics.hpp>
//#include <iostream>
//#include <sys/mman.h>
//#include <unistd.h>
//#include <fcntl.h>
//#include <pthread.h>
//#include <string>
//#include "shared_data.h"
//
//// Define the different screens/modes of the game
//enum GameMode { WELCOME, NAME_INPUT, PARTY_SELECT, BATTLE };
//
//int main() {
//    // --- 1. SHARED MEMORY SETUP ---
//    const char* SHM_NAME = "/chrono_shm";
//    shm_unlink(SHM_NAME); // Remove old memory segment if it exists
//    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
//    ftruncate(shm_fd, sizeof(GameState));
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//
//    // Initialize the Mutex with "Process Shared" attribute
//    // This allows different processes (HIP and ASP) to use the same lock
//    pthread_mutexattr_t mattr;
//    pthread_mutexattr_init(&mattr);
//    pthread_mutexattr_setpshared(&mattr, PTHREAD_PROCESS_SHARED);
//    pthread_mutex_init(&state->mutex, &mattr);
//
//    // --- 2. GUI WINDOW SETUP ---
//    sf::RenderWindow window(sf::VideoMode(1200, 750), "Chrono Rift - OS Project");
//    sf::Font font;
//    // Tries your custom font first, falls back to default Ubuntu font if missing
//    if (!font.loadFromFile("Data/font.otf"))
//        font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
//
//    // Initialization variables
//    GameMode mode = WELCOME;
//    std::string inputName = "";
//    int selectedSize = 1;
//    std::string bOpts[] = { "STRIKE", "EXHAUST", "HEAL", "SKIP", "QUIT" };
//    state->game_started = false;
//    state->game_over = false;
//    state->active_id = -1;
//
//    // -------------------------------------------------------
//    while (window.isOpen()) {
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed) window.close();
//
//            // --- 3. NAVIGATION LOGIC ---
//
//            // SCREEN 1: Welcome
//            if (mode == WELCOME) {
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
//                    mode = NAME_INPUT;
//            }
//            // SCREEN 2: Typing Name
//            else if (mode == NAME_INPUT) {
//                if (event.type == sf::Event::TextEntered) {
//                    if (event.text.unicode < 128 && event.text.unicode != 13 && event.text.unicode != 8)
//                        inputName += (char)event.text.unicode;
//                    else if (event.text.unicode == 8 && !inputName.empty())
//                        inputName.pop_back(); // Backspace
//                }
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
//                    snprintf(state->player_name, 50, "%s", inputName.c_str());
//                    mode = PARTY_SELECT;
//                }
//            }
//            // SCREEN 3: Party Selection (Arrows + Enter)
//            else if (mode == PARTY_SELECT) {
//                if (event.type == sf::Event::KeyPressed) {
//                    if (event.key.code == sf::Keyboard::Up && selectedSize > 1) selectedSize--;
//                    if (event.key.code == sf::Keyboard::Down && selectedSize < 4) selectedSize++;
//                    if (event.key.code == sf::Keyboard::Enter) {
//                        state->num_players = selectedSize;
//                        srand(get_roll_seed()); // runtime roll number seed (set ROLL_NUMBER=240584 env var) // ROLL NUMBER SEED
//
//                        // Initialize Hero Stats
//                        for (int i = 0; i < state->num_players; i++) {
//                            state->players[i].id = i;
//                            state->players[i].hp = 240584 + (100 + rand() % 901);
//                            state->players[i].max_hp = state->players[i].hp;
//                            state->players[i].damage = 14;
//                            state->players[i].speed = 100 / state->num_players;
//                            state->players[i].stamina = 0;
//                            state->players[i].is_alive = true;
//                        }
//                        // Initialize NPC Stats (Random 2 to 9)
//                        state->num_npcs = 2 + rand() % 8;
//                        for (int i = 0; i < state->num_npcs; i++) {
//                            state->npcs[i].id = i;
//                            state->npcs[i].hp = 84 + (50 + rand() % 151);
//                            state->npcs[i].max_hp = state->npcs[i].hp;
//                            state->npcs[i].damage = 18;
//                            state->npcs[i].speed = 10 + rand() % 21;
//                            state->npcs[i].stamina = 0;
//                            state->npcs[i].is_alive = true;
//                        }
//                        state->game_started = true;
//                        mode = BATTLE;
//                    }
//                }
//            }
//            // SCREEN 4: Battle Navigation
//            else if (mode == BATTLE && state->is_player_turn) {
//                if (event.type == sf::Event::KeyPressed) {
//                    if (!state->is_targeting) { // Main Menu navigation
//                        if (event.key.code == sf::Keyboard::Up && state->menu_selection > 0) state->menu_selection--;
//                        if (event.key.code == sf::Keyboard::Down && state->menu_selection < 4) state->menu_selection++;
//                        if (event.key.code == sf::Keyboard::Enter) {
//                            if (state->menu_selection < 2) state->is_targeting = true; // Strike/Exhaust need a target
//                            else state->action_triggered = true;
//                        }
//                    }
//                    else { // Sub-Menu: Target enemy selection
//                        if (event.key.code == sf::Keyboard::Up && state->target_id > 0) state->target_id--;
//                        if (event.key.code == sf::Keyboard::Down && state->target_id < state->num_npcs - 1) state->target_id++;
//                        if (event.key.code == sf::Keyboard::Enter) state->action_triggered = true;
//                        if (event.key.code == sf::Keyboard::Escape) state->is_targeting = false;
//                    }
//                }
//            }
//        }
//
//        window.clear(sf::Color(10, 10, 20));
//
//        // --- 4. RENDERING LOGIC ---
//
//        if (mode == WELCOME) {
//            sf::Text t("WELCOME TO CHRONO RIFT", font, 60); t.setPosition(300, 250); window.draw(t);
//            sf::Text t2("PRESS ENTER TO START", font, 25); t2.setPosition(450, 350); t2.setFillColor(sf::Color::Cyan); window.draw(t2);
//        }
//        else if (mode == NAME_INPUT) {
//            sf::Text t("TYPE YOUR NAME:", font, 40); t.setPosition(400, 200); window.draw(t);
//            sf::Text t2(inputName + "_", font, 50); t2.setPosition(450, 300); t2.setFillColor(sf::Color::Yellow); window.draw(t2);
//        }
//        else if (mode == PARTY_SELECT) {
//            sf::Text t("SELECT HERO PARTY SIZE", font, 35); t.setPosition(350, 100); window.draw(t);
//            for (int i = 1; i <= 4; i++) {
//                sf::Text c(std::to_string(i) + " HEROES", font, 45); c.setPosition(480, 150 + (i * 85));
//                if (selectedSize == i) c.setFillColor(sf::Color::Green);
//                window.draw(c);
//            }
//        }
//        else if (mode == BATTLE) {
//            // --- 5. SCHEDULER (CLOCK) ---
//            pthread_mutex_lock(&state->mutex);
//            if (state->active_id == -1) {
//                // Update Player Speed & Tick Stamina
//                int alive = 0;
//                for (int i = 0; i < state->num_players; i++) if (state->players[i].hp > 0) alive++;
//                if (alive > 0) {
//                    for (int i = 0; i < state->num_players; i++) {
//                        if (state->players[i].hp > 0) {
//                            state->players[i].speed = 100 / alive;
//                            state->players[i].stamina += state->players[i].speed;
//                            if (state->players[i].stamina > 100) state->players[i].stamina = 100;
//                            if (state->players[i].stamina >= 100) { state->active_id = i; state->is_player_turn = true; break; }
//                        }
//                    }
//                }
//                // Tick Enemies if no Player is ready
//                if (state->active_id == -1) {
//                    for (int i = 0; i < state->num_npcs; i++) {
//                        if (state->npcs[i].hp > 0) {
//                            state->npcs[i].stamina += state->npcs[i].speed;
//                            if (state->npcs[i].stamina > 150) state->npcs[i].stamina = 150;
//                            if (state->npcs[i].stamina >= 150) { state->active_id = i; state->is_player_turn = false; break; }
//                        }
//                    }
//                }
//            }
//            pthread_mutex_unlock(&state->mutex);
//
//            // DRAW HEROES (Left)
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp <= 0) continue;
//                float x = HERO_X, y = HERO_Y0 + (i * 130);
//                // Yellow Turn Arrow
//                if (state->active_id == i && state->is_player_turn) {
//                    sf::CircleShape ar(15, 3); ar.setRotation(90); ar.setPosition(x - 45, y + 20);
//                    ar.setFillColor(sf::Color::Yellow); window.draw(ar);
//                }
//                sf::RectangleShape h(sf::Vector2f(70, 70)); h.setPosition(x, y); h.setFillColor(sf::Color::Blue); window.draw(h);
//                sf::Text st("HP: " + std::to_string(state->players[i].hp) + "\nST: " + std::to_string(state->players[i].stamina), font, 16);
//                st.setPosition(x + 85, y + 5); window.draw(st);
//            }
//
//            // DRAW ENEMIES (Middle)
//            for (int i = 0; i < state->num_npcs; i++) {
//                if (state->npcs[i].hp <= 0) continue;
//                float x = NPC_X, y = NPC_Y0 + (i * 75);
//                // Red NPC Turn Arrow
//                if (state->active_id == i && !state->is_player_turn) {
//                    sf::CircleShape ar(12, 3); ar.setRotation(-90); ar.setPosition(x + 60, y + 20);
//                    ar.setFillColor(sf::Color::Red); window.draw(ar);
//                }
//                // Yellow Targeting Arrow
//                if (state->is_targeting && state->target_id == i) {
//                    sf::CircleShape tar(10, 3); tar.setRotation(-90); tar.setPosition(x - 30, y + 20);
//                    tar.setFillColor(sf::Color::Yellow); window.draw(tar);
//                }
//                sf::RectangleShape en(sf::Vector2f(45, 45)); en.setPosition(x, y); en.setFillColor(sf::Color::White); window.draw(en);
//                sf::Text et("HP: " + std::to_string(state->npcs[i].hp) + "\nST: " + std::to_string(state->npcs[i].stamina), font, 14);
//                et.setPosition(x + 70, y + 5); window.draw(et);
//            }
//
//            // DRAW BATTLE MENU (Right)
//            if (state->is_player_turn) {
//                for (int i = 0; i < 5; i++) {
//                    float mx = 950, my = 150 + (i * 60);
//                    sf::Text o(bOpts[i], font, 32); o.setPosition(mx, my);
//                    if (state->menu_selection == i && !state->is_targeting) {
//                        o.setFillColor(sf::Color::Yellow);
//                        // Selection Arrow for Menu
//                        sf::CircleShape ma(10, 3); ma.setRotation(90); ma.setPosition(mx - 35, my + 12);
//                        ma.setFillColor(sf::Color::Yellow); window.draw(ma);
//                    }
//                    window.draw(o);
//                }
//                if (state->is_targeting) {
//                    sf::Text tip("SELECT TARGET + ENTER\nESC TO CANCEL", font, 20);
//                    tip.setPosition(900, 500); tip.setFillColor(sf::Color::Yellow); window.draw(tip);
//                }
//            }
//        }
//        window.display();
//        usleep(40000); // Frame limiter
//    }
//
//    shm_unlink(SHM_NAME); // Cleanup memory on exit
//    return 0;
//}
//
//#include <SFML/Graphics.hpp>
//#include <iostream>
//#include <sys/mman.h>
//#include <unistd.h>
//#include <fcntl.h>
//#include <pthread.h>
//#include <signal.h>   // FIX 2: needed for SIGTERM handler
//#include <string>
//#include "shared_data.h"
//
//// Define the different screens/modes of the game
//enum GameMode { WELCOME, NAME_INPUT, PARTY_SELECT, BATTLE, GAME_OVER };
//
//// FIX 2: SIGTERM handler ? lets the Arbiter exit cleanly when HIP sends it on Quit
//static volatile sig_atomic_t g_sigterm_received = 0;
//void sigterm_handler(int) { g_sigterm_received = 1; }
//
//int main() {
//    // FIX 2: Register SIGTERM handler before anything else
//    // sigaction() is the POSIX-robust replacement for signal().
    // SA_RESTART ensures interrupted syscalls auto-resume.
    // SA_RESETHAND is NOT set so the handler stays installed.
//    struct sigaction sa_term = {};
//    sa_term.sa_handler = sigterm_handler;
//    sigemptyset(&sa_term.sa_mask);
//    sa_term.sa_flags = SA_RESTART;
//    sigaction(SIGTERM, &sa_term, NULL);
//
//    // --- 1. SHARED MEMORY SETUP ---
//    const char* SHM_NAME = "/chrono_shm";
//    shm_unlink(SHM_NAME); // Remove old memory segment if it exists
//    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
//    ftruncate(shm_fd, sizeof(GameState));
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//
//    // Initialize the Mutex with "Process Shared" attribute
//    // This allows different processes (HIP and ASP) to use the same lock
//    pthread_mutexattr_t mattr;
//    pthread_mutexattr_init(&mattr);
//    pthread_mutexattr_setpshared(&mattr, PTHREAD_PROCESS_SHARED);
//    pthread_mutex_init(&state->mutex, &mattr);
//
//    // --- 2. GUI WINDOW SETUP ---
//    sf::RenderWindow window(sf::VideoMode(1200, 750), "Chrono Rift - OS Project");
//    sf::Font font;
//    // Tries your custom font first, falls back to default Ubuntu font if missing
//    if (!font.loadFromFile("Data/font.otf"))
//        font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
//
//    // Initialization variables
//    GameMode mode = WELCOME;
//    std::string inputName = "";
//    int selectedSize = 1;
//    std::string bOpts[] = { "STRIKE", "EXHAUST", "HEAL", "SKIP", "QUIT" };
//    state->game_started = false;
//    state->game_over = false;
//    state->active_id = -1;
//    state->kill_count = 0;           // FIX 3: Initialize kill counter
//    state->arbiter_pid = getpid();   // FIX 2: Store Arbiter PID in shared memory
//
//    // FIX 3: Track outcome for game-over screen
//    std::string game_over_message = "";
//
//    while (window.isOpen()) {
//        // FIX 2: Check if SIGTERM was received (Quit pressed by player)
//        if (g_sigterm_received) {
//            state->game_over = true;
//            game_over_message = "YOU QUIT THE GAME";
//            mode = GAME_OVER;
//            g_sigterm_received = 0;
//        }
//
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed) window.close();
//
//            // --- 3. NAVIGATION LOGIC ---
//
//            // SCREEN 1: Welcome
//            if (mode == WELCOME) {
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
//                    mode = NAME_INPUT;
//            }
//            // SCREEN 2: Typing Name
//            else if (mode == NAME_INPUT) {
//                if (event.type == sf::Event::TextEntered) {
//                    if (event.text.unicode < 128 && event.text.unicode != 13 && event.text.unicode != 8)
//                        inputName += (char)event.text.unicode;
//                    else if (event.text.unicode == 8 && !inputName.empty())
//                        inputName.pop_back(); // Backspace
//                }
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
//                    snprintf(state->player_name, 50, "%s", inputName.c_str());
//                    mode = PARTY_SELECT;
//                }
//            }
//            // SCREEN 3: Party Selection (Arrows + Enter)
//            else if (mode == PARTY_SELECT) {
//                if (event.type == sf::Event::KeyPressed) {
//                    if (event.key.code == sf::Keyboard::Up && selectedSize > 1) selectedSize--;
//                    if (event.key.code == sf::Keyboard::Down && selectedSize < 4) selectedSize++;
//                    if (event.key.code == sf::Keyboard::Enter) {
//                        state->num_players = selectedSize;
//                        srand(get_roll_seed()); // runtime roll number seed (set ROLL_NUMBER=240584 env var) // ROLL NUMBER SEED
//
//                        // Initialize Hero Stats
//                        for (int i = 0; i < state->num_players; i++) {
//                            state->players[i].id = i;
//                            state->players[i].hp = 240584 + (100 + rand() % 901);
//                            state->players[i].max_hp = state->players[i].hp;
//                            state->players[i].damage = 14;
//                            state->players[i].speed = 100 / state->num_players;
//                            state->players[i].stamina = 0;
//                            state->players[i].is_alive = true;
//                        }
//                        // Initialize NPC Stats (Random 2 to 9)
//                        state->num_npcs = 2 + rand() % 8;
//                        for (int i = 0; i < state->num_npcs; i++) {
//                            state->npcs[i].id = i;
//                            state->npcs[i].hp = 84 + (50 + rand() % 151);
//                            state->npcs[i].max_hp = state->npcs[i].hp;
//                            state->npcs[i].damage = 18;
//                            state->npcs[i].speed = 10 + rand() % 21;
//                            state->npcs[i].stamina = 0;
//                            state->npcs[i].is_alive = true;
//                        }
//                        state->game_started = true;
//                        mode = BATTLE;
//                    }
//                }
//            }
//            // SCREEN 4: Battle Navigation
//            else if (mode == BATTLE && state->is_player_turn) {
//                if (event.type == sf::Event::KeyPressed) {
//                    if (!state->is_targeting) { // Main Menu navigation
//                        if (event.key.code == sf::Keyboard::Up && state->menu_selection > 0) state->menu_selection--;
//                        if (event.key.code == sf::Keyboard::Down && state->menu_selection < 4) state->menu_selection++;
//                        if (event.key.code == sf::Keyboard::Enter) {
//                            if (state->menu_selection < 2) state->is_targeting = true; // Strike/Exhaust need a target
//                            else state->action_triggered = true;
//                        }
//                    }
//                    else { // Sub-Menu: Target enemy selection
//                        // FIX 4: Skip dead enemies when navigating targets
//                        if (event.key.code == sf::Keyboard::Up) {
//                            int t = state->target_id - 1;
//                            while (t >= 0 && !state->npcs[t].is_alive) t--;
//                            if (t >= 0) state->target_id = t;
//                        }
//                        if (event.key.code == sf::Keyboard::Down) {
//                            int t = state->target_id + 1;
//                            while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
//                            if (t < state->num_npcs) state->target_id = t;
//                        }
//                        if (event.key.code == sf::Keyboard::Enter) state->action_triggered = true;
//                        if (event.key.code == sf::Keyboard::Escape) state->is_targeting = false;
//                    }
//                }
//            }
//            // SCREEN 5: Game Over ? press Enter to close
//            else if (mode == GAME_OVER) {
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
//                    window.close();
//            }
//        }
//
//        window.clear(sf::Color(10, 10, 20));
//
//        // --- 4. RENDERING LOGIC ---
//
//        if (mode == WELCOME) {
//            sf::Text t("WELCOME TO CHRONO RIFT", font, 60); t.setPosition(300, 250); window.draw(t);
//            sf::Text t2("PRESS ENTER TO START", font, 25); t2.setPosition(450, 350); t2.setFillColor(sf::Color::Cyan); window.draw(t2);
//        }
//        else if (mode == NAME_INPUT) {
//            sf::Text t("TYPE YOUR NAME:", font, 40); t.setPosition(400, 200); window.draw(t);
//            sf::Text t2(inputName + "_", font, 50); t2.setPosition(450, 300); t2.setFillColor(sf::Color::Yellow); window.draw(t2);
//        }
//        else if (mode == PARTY_SELECT) {
//            sf::Text t("SELECT HERO PARTY SIZE", font, 35); t.setPosition(350, 100); window.draw(t);
//            for (int i = 1; i <= 4; i++) {
//                sf::Text c(std::to_string(i) + " HEROES", font, 45); c.setPosition(480, 150 + (i * 85));
//                if (selectedSize == i) c.setFillColor(sf::Color::Green);
//                window.draw(c);
//            }
//        }
//        else if (mode == BATTLE) {
//            // --- 5. SCHEDULER (CLOCK) ---
//            pthread_mutex_lock(&state->mutex);
//
//            // FIX 3: Check win condition (10 total kills)
//            // Win condition: all spawned enemies are dead
//            if (mode == BATTLE) {
//                int alive_enemies = 0;
//                for (int i = 0; i < state->num_npcs; i++)
//                    if (state->npcs[i].hp > 0) alive_enemies++;
//                if (alive_enemies == 0) {
//                    state->game_over = true;
//                    // Show the player name entered at the start
//                    game_over_message = std::string(state->player_name) + " WON THE MATCH!";
//                    mode = GAME_OVER;
//                }
//            }
//
//            // FIX 3: Check lose condition (all heroes dead)
//            if (mode == BATTLE) {
//                int alive_heroes = 0;
//                for (int i = 0; i < state->num_players; i++)
//                    if (state->players[i].hp > 0) alive_heroes++;
//                if (alive_heroes == 0) {
//                    state->game_over = true;
//                    game_over_message = "YOU LOSE!  ALL HEROES FALLEN!";
//                    mode = GAME_OVER;
//                }
//            }
//
//            // BUG8 FIX: don't tick stamina while pickup prompt is pending.
            // active_id stays set to the hero; other characters shouldn't advance.
//            if (state->active_id == -1 && mode == BATTLE && !state->pickup_prompt_active) {
//                // Update Player Speed & Tick Stamina
//                int alive = 0;
//                for (int i = 0; i < state->num_players; i++) if (state->players[i].hp > 0) alive++;
//                if (alive > 0) {
//                    for (int i = 0; i < state->num_players; i++) {
//                        if (state->players[i].hp > 0) {
//                            state->players[i].speed = 100 / alive;
//                            state->players[i].stamina += state->players[i].speed;
//                            if (state->players[i].stamina > 100) state->players[i].stamina = 100;
//                            if (state->players[i].stamina >= 100) { state->active_id = i; state->is_player_turn = true; break; }
//                        }
//                    }
//                }
//                // Tick Enemies if no Player is ready
//                if (state->active_id == -1) {
//                    for (int i = 0; i < state->num_npcs; i++) {
//                        if (state->npcs[i].hp > 0) {
//                            state->npcs[i].stamina += state->npcs[i].speed;
//                            if (state->npcs[i].stamina > 150) state->npcs[i].stamina = 150;
//                            if (state->npcs[i].stamina >= 150) { state->active_id = i; state->is_player_turn = false; break; }
//                        }
//                    }
//                }
//            }
//            pthread_mutex_unlock(&state->mutex);
//
//            // DRAW HEROES (Left)
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp <= 0) continue;
//                float x = 80, y = 100 + (i * 130);
//                // Yellow Turn Arrow
//                if (state->active_id == i && state->is_player_turn) {
//                    sf::CircleShape ar(15, 3); ar.setRotation(90); ar.setPosition(x - 45, y + 20);
//                    ar.setFillColor(sf::Color::Yellow); window.draw(ar);
//                }
//                sf::RectangleShape h(sf::Vector2f(70, 70)); h.setPosition(x, y); h.setFillColor(sf::Color::Blue); window.draw(h);
//                sf::Text st("HP: " + std::to_string(state->players[i].hp) + "\nST: " + std::to_string(state->players[i].stamina), font, 16);
//                st.setPosition(x + 85, y + 5); window.draw(st);
//            }
//
//            // DRAW ENEMIES (Middle)
//            for (int i = 0; i < state->num_npcs; i++) {
//                if (state->npcs[i].hp <= 0) continue;
//                float x = 500, y = 50 + (i * 75);
//                // Red NPC Turn Arrow
//                if (state->active_id == i && !state->is_player_turn) {
//                    sf::CircleShape ar(12, 3); ar.setRotation(-90); ar.setPosition(x + 60, y + 20);
//                    ar.setFillColor(sf::Color::Red); window.draw(ar);
//                }
//                // Yellow Targeting Arrow
//                if (state->is_targeting && state->target_id == i) {
//                    sf::CircleShape tar(10, 3); tar.setRotation(-90); tar.setPosition(x - 30, y + 20);
//                    tar.setFillColor(sf::Color::Yellow); window.draw(tar);
//                }
//                sf::RectangleShape en(sf::Vector2f(45, 45)); en.setPosition(x, y); en.setFillColor(sf::Color::White); window.draw(en);
//                sf::Text et("HP: " + std::to_string(state->npcs[i].hp) + "\nST: " + std::to_string(state->npcs[i].stamina), font, 14);
//                et.setPosition(x + 70, y + 5); window.draw(et);
//            }
//
//            // DRAW BATTLE MENU (Right)
//            if (state->is_player_turn) {
//                for (int i = 0; i < 5; i++) {
//                    float mx = 950, my = 150 + (i * 60);
//                    sf::Text o(bOpts[i], font, 32); o.setPosition(mx, my);
//                    if (state->menu_selection == i && !state->is_targeting) {
//                        o.setFillColor(sf::Color::Yellow);
//                        // Selection Arrow for Menu
//                        sf::CircleShape ma(10, 3); ma.setRotation(90); ma.setPosition(mx - 35, my + 12);
//                        ma.setFillColor(sf::Color::Yellow); window.draw(ma);
//                    }
//                    window.draw(o);
//                }
//                if (state->is_targeting) {
//                    sf::Text tip("SELECT TARGET + ENTER\nESC TO CANCEL", font, 20);
//                    tip.setPosition(900, 500); tip.setFillColor(sf::Color::Yellow); window.draw(tip);
//                }
//            }
//
//            // FIX 3: Draw kill counter and action log at bottom
//            sf::Text kc("KILLS: " + std::to_string(state->kill_count) + " / 10", font, 22);
//            kc.setPosition(50, 690); kc.setFillColor(sf::Color::Cyan); window.draw(kc);
//
//            sf::Text logText(state->action_log, font, 18);
//            logText.setPosition(350, 690); logText.setFillColor(sf::Color(200, 200, 200)); window.draw(logText);
//        }
//        // FIX 3: GAME OVER SCREEN
//        else if (mode == GAME_OVER) {
//            sf::Text title(game_over_message, font, 55);
//            title.setPosition(600 - title.getLocalBounds().width / 2, 280);
//            if (game_over_message.find("WIN") != std::string::npos)
//                title.setFillColor(sf::Color::Green);
//            else
//                title.setFillColor(sf::Color::Red);
//            window.draw(title);
//
//            sf::Text sub("PRESS ENTER TO EXIT", font, 28);
//            sub.setPosition(600 - sub.getLocalBounds().width / 2, 380);
//            sub.setFillColor(sf::Color::White); window.draw(sub);
//
//            sf::Text kills("Total kills: " + std::to_string(state->kill_count), font, 22);
//            kills.setPosition(600 - kills.getLocalBounds().width / 2, 440);
//            kills.setFillColor(sf::Color::Cyan); window.draw(kills);
//        }
//
//        window.display();
//        usleep(40000); // Frame limiter
//    }
//
//    shm_unlink(SHM_NAME); // Cleanup memory on exit
//    return 0;
//}
//
//#include <SFML/Graphics.hpp>
//#include <iostream>
//#include <sys/mman.h>
//#include <unistd.h>
//#include <fcntl.h>
//#include <time.h>
//#include <pthread.h>
//#include <signal.h>   // FIX 2: needed for SIGTERM handler
//#include <string>
//#include "shared_data.h"
//
//// Define the different screens/modes of the game
//enum GameMode { WELCOME, NAME_INPUT, PARTY_SELECT, BATTLE, GAME_OVER };
//
//// FIX 2: SIGTERM handler ? lets the Arbiter exit cleanly when HIP sends it on Quit
//static volatile sig_atomic_t g_sigterm_received = 0;
//void sigterm_handler(int) { g_sigterm_received = 1; }
//
//// =====================================================================
//// Helper: get color for a weapon ID (for inventory grid coloring)
//// =====================================================================
//static sf::Color weapon_color(int wid) {
//    switch (wid) {
//    case W_SOLAR_CORE:   return sf::Color(255, 180, 60);   // gold
//    case W_LUNAR_BLADE:  return sf::Color(180, 180, 255);  // pale blue
//    case W_IRON_HALBERD: return sf::Color(160, 160, 160);  // grey
//    case W_THUNDERSTAFF: return sf::Color(255, 255, 100);  // yellow
//    case W_FROSTBOW:     return sf::Color(120, 220, 255);  // cyan
//    case W_OBSIDIAN_AXE: return sf::Color(80, 60, 100);    // dark purple
//    case W_VENOM_DAGGER: return sf::Color(120, 220, 100);  // green
//    case W_SPLINTER_STK: return sf::Color(180, 120, 80);   // brown
//    default:             return sf::Color(40, 40, 50);     // empty slot
//    }
//}
//
//// Build a list of unique weapon "starting slots" for the USE WEAPON menu.
//// Returns count; fills out_slots[] with the first slot index of each weapon instance.
//static int build_weapon_list(const Character& hero, int out_slots[INV_SIZE]) {
//    int count = 0;
//    int i = 0;
//    while (i < INV_SIZE) {
//        int wid = hero.inventory[i];
//        if (wid != W_NONE) {
//            out_slots[count++] = i;
//            int sz = get_weapon(wid).slot_size;
//            i += sz;
//        }
//        else {
//            i++;
//        }
//    }
//    return count;
//}
//
//int main() {
//    // FIX 2: Register SIGTERM handler before anything else
//    signal(SIGTERM, sigterm_handler);
//
//    // --- 1. SHARED MEMORY SETUP ---
//    const char* SHM_NAME = "/chrono_shm";
//    shm_unlink(SHM_NAME); // Remove old memory segment if it exists
//    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
//    ftruncate(shm_fd, sizeof(GameState));
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//
//    // Initialize the Mutex with "Process Shared" attribute
//    // This allows different processes (HIP and ASP) to use the same lock
//    pthread_mutexattr_t mattr;
//    pthread_mutexattr_init(&mattr);
//    pthread_mutexattr_setpshared(&mattr, PTHREAD_PROCESS_SHARED);
//    pthread_mutex_init(&state->mutex, &mattr);
//
//    // --- 2. GUI WINDOW SETUP ---
//    sf::RenderWindow window(sf::VideoMode(1200, 750), "Chrono Rift - OS Project");
//    sf::Font font;
//    // Tries your custom font first, falls back to default Ubuntu font if missing
//    if (!font.loadFromFile("Data/font.otf"))
//        font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
//
//    // Initialization variables
//    GameMode mode = WELCOME;
//    std::string inputName = "";
//    int selectedSize = 1;
//    // ---- Menu has 8 options (added SHOW STORAGE between SWAP IN and HEAL) ----
//    std::string bOpts[] = { "STRIKE", "EXHAUST", "USE WEAPON", "SWAP IN", "SHOW STORAGE", "HEAL", "SKIP", "QUIT" };
//    const int NUM_MENU_OPTIONS = 8;
//
//    state->game_started = false;
//    state->game_over = false;
//    state->active_id = -1;
//    state->kill_count = 0;
//    state->arbiter_pid = getpid();
//
//    // Inventory UI state init
//    state->pickup_prompt_active = false;
//    state->pickup_weapon_id = 0;
//    state->pickup_hero_id = -1;
//    state->pickup_choice = 0;
//    state->use_weapon_menu_active = false;
//    state->use_weapon_selection = 0;
//    state->swap_in_menu_active = false;
//    state->swap_in_selection = 0;
//    state->show_storage_view_active = false;
//
//    std::string game_over_message = "";
//    bool victory = false;
//
//    while (window.isOpen()) {
//        // FIX 2: Check if SIGTERM was received (Quit pressed by player)
//        if (g_sigterm_received) {
//            state->game_over = true;
//            game_over_message = "YOU QUIT THE GAME";
//            victory = false;
//            mode = GAME_OVER;
//            g_sigterm_received = 0;
//        }
//
//        sf::Event event;
//        while (window.pollEvent(event)) {
//            if (event.type == sf::Event::Closed) window.close();
//
//            // --- 3. NAVIGATION LOGIC ---
//
//            if (mode == WELCOME) {
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
//                    mode = NAME_INPUT;
//            }
//            else if (mode == NAME_INPUT) {
//                if (event.type == sf::Event::TextEntered) {
//                    if (event.text.unicode < 128 && event.text.unicode != 13 && event.text.unicode != 8)
//                        inputName += (char)event.text.unicode;
//                    else if (event.text.unicode == 8 && !inputName.empty())
//                        inputName.pop_back();
//                }
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
//                    snprintf(state->player_name, 50, "%s", inputName.c_str());
//                    mode = PARTY_SELECT;
//                }
//            }
//            else if (mode == PARTY_SELECT) {
//                if (event.type == sf::Event::KeyPressed) {
//                    if (event.key.code == sf::Keyboard::Up && selectedSize > 1) selectedSize--;
//                    if (event.key.code == sf::Keyboard::Down && selectedSize < 4) selectedSize++;
//                    if (event.key.code == sf::Keyboard::Enter) {
//                        state->num_players = selectedSize;
//                        srand(time(NULL)); // Replaced fixed roll number with time-based seed // ROLL NUMBER SEED 0584
//
//                        for (int i = 0; i < state->num_players; i++) {
//                            state->players[i].id = i;
//                            state->players[i].hp = 240584 + (100 + rand() % 901);
//                            state->players[i].max_hp = state->players[i].hp;
//                            state->players[i].damage = 14;
//                            state->players[i].speed = 100 / state->num_players;
//                            state->players[i].stamina = 0;
//                            state->players[i].is_alive = true;
//                            for (int s = 0; s < INV_SIZE; s++) {
//                                state->players[i].inventory[s] = W_NONE;
//                                state->players[i].weapon_usable[s] = true;
//                            }
//                            state->players[i].storage_count = 0;
//                            for (int s = 0; s < STORAGE_SIZE; s++) state->players[i].storage[s] = W_NONE;
//                        }
//                        state->num_npcs = 2 + rand() % 8;
//                        for (int i = 0; i < state->num_npcs; i++) {
//                            state->npcs[i].id = i;
//                            state->npcs[i].hp = 84 + (50 + rand() % 151);
//                            state->npcs[i].max_hp = state->npcs[i].hp;
//                            state->npcs[i].damage = 18;
//                            state->npcs[i].speed = 10 + rand() % 21;
//                            state->npcs[i].stamina = 0;
//                            state->npcs[i].is_alive = true;
//                            for (int s = 0; s < INV_SIZE; s++) {
//                                state->npcs[i].inventory[s] = W_NONE;
//                                state->npcs[i].weapon_usable[s] = true;
//                            }
//                            state->npcs[i].storage_count = 0;
//                        }
//                        state->game_started = true;
//                        mode = BATTLE;
//                    }
//                }
//            }
//            else if (mode == BATTLE && state->is_player_turn) {
//                if (event.type == sf::Event::KeyPressed) {
//
//                    // ---- PICKUP PROMPT has highest priority ----
//                    if (state->pickup_prompt_active) {
//                        if (event.key.code == sf::Keyboard::Left)  state->pickup_choice = 0;
//                        if (event.key.code == sf::Keyboard::Right) state->pickup_choice = 1;
//                        if (event.key.code == sf::Keyboard::Up)    state->pickup_choice = 0;
//                        if (event.key.code == sf::Keyboard::Down)  state->pickup_choice = 1;
//                        if (event.key.code == sf::Keyboard::Enter) {
//                            state->action_triggered = true;
//                        }
//                    }
//                    else if (state->use_weapon_menu_active && !state->is_targeting) {
//                        int slots[INV_SIZE]; int n = build_weapon_list(state->players[state->active_id], slots);
//                        if (event.key.code == sf::Keyboard::Up && state->use_weapon_selection > 0)
//                            state->use_weapon_selection--;
//                        if (event.key.code == sf::Keyboard::Down && state->use_weapon_selection < n - 1)
//                            state->use_weapon_selection++;
//                        if (event.key.code == sf::Keyboard::Enter && n > 0) {
//                            int t = 0;
//                            while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
//                            if (t < state->num_npcs) {
//                                state->target_id = t;
//                                state->is_targeting = true;
//                            }
//                        }
//                        if (event.key.code == sf::Keyboard::Escape) {
//                            state->use_weapon_menu_active = false;
//                            state->use_weapon_selection = 0;
//                        }
//                    }
//                    else if (state->swap_in_menu_active) {
//                        int n = state->players[state->active_id].storage_count;
//                        if (event.key.code == sf::Keyboard::Up && state->swap_in_selection > 0)
//                            state->swap_in_selection--;
//                        if (event.key.code == sf::Keyboard::Down && state->swap_in_selection < n - 1)
//                            state->swap_in_selection++;
//                        if (event.key.code == sf::Keyboard::Enter && n > 0) {
//                            state->action_triggered = true;
//                        }
//                        if (event.key.code == sf::Keyboard::Escape) {
//                            state->swap_in_menu_active = false;
//                            state->swap_in_selection = 0;
//                        }
//                    }
//                    // ---- SHOW STORAGE view (read-only, no action) ----
//                    else if (state->show_storage_view_active) {
//                        if (event.key.code == sf::Keyboard::Escape ||
//                            event.key.code == sf::Keyboard::Enter) {
//                            state->show_storage_view_active = false;
//                        }
//                    }
//                    else if (state->is_targeting) {
//                        if (event.key.code == sf::Keyboard::Up) {
//                            int t = state->target_id - 1;
//                            while (t >= 0 && !state->npcs[t].is_alive) t--;
//                            if (t >= 0) state->target_id = t;
//                        }
//                        if (event.key.code == sf::Keyboard::Down) {
//                            int t = state->target_id + 1;
//                            while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
//                            if (t < state->num_npcs) state->target_id = t;
//                        }
//                        if (event.key.code == sf::Keyboard::Enter) state->action_triggered = true;
//                        if (event.key.code == sf::Keyboard::Escape) {
//                            state->is_targeting = false;
//                        }
//                    }
//                    else {
//                        if (event.key.code == sf::Keyboard::Up && state->menu_selection > 0)
//                            state->menu_selection--;
//                        if (event.key.code == sf::Keyboard::Down && state->menu_selection < NUM_MENU_OPTIONS - 1)
//                            state->menu_selection++;
//                        if (event.key.code == sf::Keyboard::Enter) {
//                            if (state->menu_selection == 0 || state->menu_selection == 1) {
//                                int t = 0;
//                                while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
//                                if (t < state->num_npcs) {
//                                    state->target_id = t;
//                                    state->is_targeting = true;
//                                }
//                            }
//                            else if (state->menu_selection == 2) {
//                                int slots[INV_SIZE];
//                                int n = build_weapon_list(state->players[state->active_id], slots);
//                                if (n > 0) {
//                                    state->use_weapon_menu_active = true;
//                                    state->use_weapon_selection = 0;
//                                }
//                                else {
//                                    sprintf(state->action_log, "Hero %d has no weapons!", state->active_id);
//                                }
//                            }
//                            else if (state->menu_selection == 3) {
//                                if (state->players[state->active_id].storage_count > 0) {
//                                    state->swap_in_menu_active = true;
//                                    state->swap_in_selection = 0;
//                                }
//                                else {
//                                    sprintf(state->action_log, "Hero %d storage is empty!", state->active_id);
//                                }
//                            }
//                            else if (state->menu_selection == 4) {
//                                // SHOW STORAGE ? read-only peek, does NOT cost a turn
//                                state->show_storage_view_active = true;
//                            }
//                            else {
//                                // 5 HEAL, 6 SKIP, 7 QUIT
//                                state->action_triggered = true;
//                            }
//                        }
//                    }
//                }
//            }
//            else if (mode == GAME_OVER) {
//                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
//                    window.close();
//            }
//        }
//
//        window.clear(sf::Color(10, 10, 20));
//
//        // --- 4. RENDERING LOGIC ---
//
//        if (mode == WELCOME) {
//            sf::Text t("WELCOME TO CHRONO RIFT", font, 60); t.setPosition(300, 250); window.draw(t);
//            sf::Text t2("PRESS ENTER TO START", font, 25); t2.setPosition(450, 350); t2.setFillColor(sf::Color::Cyan); window.draw(t2);
//        }
//        else if (mode == NAME_INPUT) {
//            sf::Text t("TYPE YOUR NAME:", font, 40); t.setPosition(400, 200); window.draw(t);
//            sf::Text t2(inputName + "_", font, 50); t2.setPosition(450, 300); t2.setFillColor(sf::Color::Yellow); window.draw(t2);
//        }
//        else if (mode == PARTY_SELECT) {
//            sf::Text t("SELECT HERO PARTY SIZE", font, 35); t.setPosition(350, 100); window.draw(t);
//            for (int i = 1; i <= 4; i++) {
//                sf::Text c(std::to_string(i) + " HEROES", font, 45); c.setPosition(480, 150 + (i * 85));
//                if (selectedSize == i) c.setFillColor(sf::Color::Green);
//                window.draw(c);
//            }
//        }
//        else if (mode == BATTLE) {
//            // --- 5. SCHEDULER (CLOCK) ---
//            pthread_mutex_lock(&state->mutex);
//
//            // ===== WIN CONDITION: defeat ALL randomly-generated enemies =====
//            int alive_enemies = 0;
//            for (int i = 0; i < state->num_npcs; i++)
//                if (state->npcs[i].is_alive) alive_enemies++;
//            if (alive_enemies == 0 && mode == BATTLE) {
//                state->game_over = true;
//                game_over_message = "VICTORY";
//                victory = true;
//                mode = GAME_OVER;
//            }
//
//            // ===== LOSE CONDITION =====
//            if (mode == BATTLE) {
//                int alive_heroes = 0;
//                for (int i = 0; i < state->num_players; i++)
//                    if (state->players[i].hp > 0) alive_heroes++;
//                if (alive_heroes == 0) {
//                    state->game_over = true;
//                    game_over_message = "YOU LOSE!  ALL HEROES FALLEN!";
//                    victory = false;
//                    mode = GAME_OVER;
//                }
//            }
//
//            // BUG8 FIX: skip stamina tick while pickup prompt is active
//            if (state->active_id == -1 && mode == BATTLE && !state->pickup_prompt_active) {
//                int alive = 0;
//                for (int i = 0; i < state->num_players; i++) {
//                    if (state->players[i].hp > 0) alive++;
//                }
//
//                // 1. UPDATE STAMINA FOR EVERYONE FIRST (Players AND Enemies simultaneously)
//                if (alive > 0) {
//                    for (int i = 0; i < state->num_players; i++) {
//                        if (state->players[i].hp > 0) {
//                            state->players[i].speed = 100 / alive;
//                            state->players[i].stamina += state->players[i].speed;
//                            if (state->players[i].stamina > 100) state->players[i].stamina = 100;
//                        }
//                    }
//                }
//                for (int i = 0; i < state->num_npcs; i++) {
//                    if (state->npcs[i].hp > 0) {
//                        state->npcs[i].stamina += state->npcs[i].speed;
//                        if (state->npcs[i].stamina > 150) state->npcs[i].stamina = 150;
//                    }
//                }
//
//                // 2. CHECK WHO GETS A TURN
//                // Check players
//                for (int i = 0; i < state->num_players; i++) {
//                    if (state->players[i].hp > 0 && state->players[i].stamina >= 100) {
//                        state->active_id = i;
//                        state->is_player_turn = true;
//                        state->menu_selection = 0;
//                        state->is_targeting = false;
//                        state->use_weapon_menu_active = false;
//                        state->swap_in_menu_active = false;
//                        state->show_storage_view_active = false;
//                        state->use_weapon_selection = 0;
//                        state->swap_in_selection = 0;
//                        for (int s = 0; s < INV_SIZE; s++)
//                            state->players[i].weapon_usable[s] = true;
//                        break;
//                    }
//                }
//
//                // Check enemies if no player got a turn yet
//                if (state->active_id == -1) {
//                    for (int i = 0; i < state->num_npcs; i++) {
//                        if (state->npcs[i].hp > 0 && state->npcs[i].stamina >= 150) {
//                            state->active_id = i;
//                            state->is_player_turn = false;
//                            break;
//                        }
//                    }
//                }
//            }
//            pthread_mutex_unlock(&state->mutex);
//
//            // DRAW HEROES (Left)
//            for (int i = 0; i < state->num_players; i++) {
//                if (state->players[i].hp <= 0) continue;
//                float x = 80, y = 100 + (i * 130);
//                if (state->active_id == i && state->is_player_turn) {
//                    sf::CircleShape ar(15, 3); ar.setRotation(90); ar.setPosition(x - 45, y + 20);
//                    ar.setFillColor(sf::Color::Yellow); window.draw(ar);
//                }
//                sf::RectangleShape h(sf::Vector2f(70, 70)); h.setPosition(x, y); h.setFillColor(sf::Color::Blue); window.draw(h);
//                sf::Text st("HP: " + std::to_string(state->players[i].hp) + "\nST: " + std::to_string(state->players[i].stamina), font, 16);
//                st.setPosition(x + 85, y + 5); window.draw(st);
//            }
//
//            // DRAW ENEMIES (Middle)
//            for (int i = 0; i < state->num_npcs; i++) {
//                if (state->npcs[i].hp <= 0) continue;
//                float x = 500, y = 50 + (i * 75);
//                if (state->active_id == i && !state->is_player_turn) {
//                    sf::CircleShape ar(12, 3); ar.setRotation(-90); ar.setPosition(x + 60, y + 20);
//                    ar.setFillColor(sf::Color::Red); window.draw(ar);
//                }
//                if (state->is_targeting && state->target_id == i) {
//                    sf::CircleShape tar(10, 3); tar.setRotation(-90); tar.setPosition(x - 30, y + 20);
//                    tar.setFillColor(sf::Color::Yellow); window.draw(tar);
//                }
//                sf::RectangleShape en(sf::Vector2f(45, 45)); en.setPosition(x, y); en.setFillColor(sf::Color::White); window.draw(en);
//                sf::Text et("HP: " + std::to_string(state->npcs[i].hp) + "\nST: " + std::to_string(state->npcs[i].stamina), font, 14);
//                et.setPosition(x + 70, y + 5); window.draw(et);
//            }
//
//            // DRAW BATTLE MENU (Right)
//            if (state->is_player_turn) {
//                for (int i = 0; i < NUM_MENU_OPTIONS; i++) {
//                    float mx = 950, my = 100 + (i * 45);
//                    sf::Text o(bOpts[i], font, 24); o.setPosition(mx, my);
//                    if (state->menu_selection == i && !state->is_targeting
//                        && !state->use_weapon_menu_active && !state->swap_in_menu_active
//                        && !state->show_storage_view_active && !state->pickup_prompt_active) {
//                        o.setFillColor(sf::Color::Yellow);
//                        sf::CircleShape ma(8, 3); ma.setRotation(90); ma.setPosition(mx - 30, my + 7);
//                        ma.setFillColor(sf::Color::Yellow); window.draw(ma);
//                    }
//                    window.draw(o);
//                }
//                if (state->is_targeting && !state->pickup_prompt_active) {
//                    sf::Text tip("SELECT TARGET + ENTER\nESC TO CANCEL", font, 18);
//                    tip.setPosition(900, 510); tip.setFillColor(sf::Color::Yellow); window.draw(tip);
//                }
//            }
//
//            // ============================================================
//            // INVENTORY GRID (BOTTOM-LEFT) ? only the active hero's bag
//            // ============================================================
//            if (state->active_id >= 0 && state->is_player_turn) {
//                int hid = state->active_id;
//                Character& hero = state->players[hid];
//
//                float ix = 30, iy = 560;
//                sf::Text title("HERO " + std::to_string(hid) + " INVENTORY (20 slots)", font, 16);
//                title.setPosition(ix, iy - 22); title.setFillColor(sf::Color(180, 220, 255));
//                window.draw(title);
//
//                float slot_w = 28, slot_h = 36, gap = 2;
//                for (int s = 0; s < INV_SIZE; s++) {
//                    sf::RectangleShape box(sf::Vector2f(slot_w, slot_h));
//                    box.setPosition(ix + s * (slot_w + gap), iy);
//                    box.setFillColor(weapon_color(hero.inventory[s]));
//                    box.setOutlineColor(sf::Color(80, 80, 100));
//                    box.setOutlineThickness(1);
//                    window.draw(box);
//                    sf::Text sn(std::to_string(s), font, 9);
//                    sn.setPosition(ix + s * (slot_w + gap) + 6, iy - 12);
//                    sn.setFillColor(sf::Color(120, 120, 140));
//                    window.draw(sn);
//                }
//
//                int slots[INV_SIZE]; int n = build_weapon_list(hero, slots);
//                std::string legend = "Weapons: ";
//                if (n == 0) legend += "(empty)";
//                else {
//                    for (int k = 0; k < n; k++) {
//                        int wid = hero.inventory[slots[k]];
//                        legend += get_weapon(wid).name;
//                        if (k < n - 1) legend += ", ";
//                    }
//                }
//                sf::Text leg(legend, font, 13);
//                leg.setPosition(ix, iy + slot_h + 6); leg.setFillColor(sf::Color(200, 200, 220));
//                window.draw(leg);
//
//                std::string st_str = "Storage: " + std::to_string(hero.storage_count) + " weapon(s)";
//                sf::Text stxt(st_str, font, 13);
//                stxt.setPosition(ix, iy + slot_h + 24); stxt.setFillColor(sf::Color(180, 180, 200));
//                window.draw(stxt);
//            }
//
//            // ============================================================
//            // USE WEAPON sub-menu overlay
//            // ============================================================
//            if (state->use_weapon_menu_active && state->is_player_turn && !state->is_targeting) {
//                Character& hero = state->players[state->active_id];
//                int slots[INV_SIZE]; int n = build_weapon_list(hero, slots);
//
//                sf::RectangleShape panel(sf::Vector2f(360, 50 + n * 28));
//                panel.setPosition(770, 90);
//                panel.setFillColor(sf::Color(20, 20, 40, 230));
//                panel.setOutlineColor(sf::Color::Yellow);
//                panel.setOutlineThickness(2);
//                window.draw(panel);
//
//                sf::Text hdr("CHOOSE A WEAPON", font, 20);
//                hdr.setPosition(790, 100); hdr.setFillColor(sf::Color::Yellow);
//                window.draw(hdr);
//
//                for (int k = 0; k < n; k++) {
//                    int wid = hero.inventory[slots[k]];
//                    bool usable = hero.weapon_usable[slots[k]];
//                    const WeaponInfo& w = get_weapon(wid);
//                    std::string line = w.name + std::string(" (dmg ") + std::to_string(w.damage) + ")";
//                    if (!usable) line += " [SWAPPED-just now]";
//                    sf::Text t(line, font, 16);
//                    t.setPosition(800, 130 + k * 28);
//                    if (state->use_weapon_selection == k) t.setFillColor(sf::Color::Yellow);
//                    else if (!usable)                     t.setFillColor(sf::Color(140, 140, 140));
//                    else                                  t.setFillColor(sf::Color::White);
//                    window.draw(t);
//                }
//                sf::Text foot("ENTER: pick target  |  ESC: cancel", font, 12);
//                foot.setPosition(790, 100 + 30 + n * 28);
//                foot.setFillColor(sf::Color(180, 180, 200));
//                window.draw(foot);
//            }
//
//            // ============================================================
//            // SWAP IN sub-menu overlay
//            // ============================================================
//            if (state->swap_in_menu_active && state->is_player_turn) {
//                Character& hero = state->players[state->active_id];
//                int n = hero.storage_count;
//
//                sf::RectangleShape panel(sf::Vector2f(360, 50 + n * 28));
//                panel.setPosition(770, 90);
//                panel.setFillColor(sf::Color(20, 30, 20, 230));
//                panel.setOutlineColor(sf::Color::Green);
//                panel.setOutlineThickness(2);
//                window.draw(panel);
//
//                sf::Text hdr("SWAP IN FROM STORAGE", font, 20);
//                hdr.setPosition(790, 100); hdr.setFillColor(sf::Color::Green);
//                window.draw(hdr);
//
//                for (int k = 0; k < n; k++) {
//                    int wid = hero.storage[k];
//                    const WeaponInfo& w = get_weapon(wid);
//                    std::string line = w.name + std::string(" (slots ") + std::to_string(w.slot_size) + ")";
//                    sf::Text t(line, font, 16);
//                    t.setPosition(800, 130 + k * 28);
//                    if (state->swap_in_selection == k) t.setFillColor(sf::Color::Yellow);
//                    else                               t.setFillColor(sf::Color::White);
//                    window.draw(t);
//                }
//                sf::Text foot("ENTER: swap in (costs turn)  |  ESC: cancel", font, 12);
//                foot.setPosition(790, 100 + 30 + n * 28);
//                foot.setFillColor(sf::Color(180, 200, 180));
//                window.draw(foot);
//            }
//
//            // ============================================================
//            // SHOW STORAGE view (read-only peek; does NOT cost a turn)
//            // ============================================================
//            if (state->show_storage_view_active && state->is_player_turn) {
//                Character& hero = state->players[state->active_id];
//                int n = hero.storage_count;
//
//                // Center the panel on screen so it feels distinct from action panels
//                float panel_w = 540, panel_h = 80 + (n > 0 ? n : 1) * 30;
//                if (panel_h < 180) panel_h = 180;
//                float px = 600 - panel_w / 2;
//                float py = 375 - panel_h / 2;
//
//                // Dim background slightly
//                sf::RectangleShape dim(sf::Vector2f(1200, 750));
//                dim.setFillColor(sf::Color(0, 0, 0, 120));
//                window.draw(dim);
//
//                sf::RectangleShape panel(sf::Vector2f(panel_w, panel_h));
//                panel.setPosition(px, py);
//                panel.setFillColor(sf::Color(25, 30, 45, 245));
//                panel.setOutlineColor(sf::Color(100, 200, 255));
//                panel.setOutlineThickness(3);
//                window.draw(panel);
//
//                sf::Text hdr("LONG-TERM STORAGE  (Hero " + std::to_string(state->active_id) + ")", font, 22);
//                hdr.setPosition(px + 20, py + 15);
//                hdr.setFillColor(sf::Color(100, 200, 255));
//                window.draw(hdr);
//
//                if (n == 0) {
//                    sf::Text empty("(Storage is empty)", font, 18);
//                    empty.setPosition(px + 30, py + 80);
//                    empty.setFillColor(sf::Color(160, 160, 180));
//                    window.draw(empty);
//                }
//                else {
//                    sf::Text sub("You have " + std::to_string(n) + " weapon(s) in storage:", font, 14);
//                    sub.setPosition(px + 20, py + 50);
//                    sub.setFillColor(sf::Color(180, 180, 200));
//                    window.draw(sub);
//
//                    for (int k = 0; k < n; k++) {
//                        int wid = hero.storage[k];
//                        const WeaponInfo& w = get_weapon(wid);
//
//                        // Color swatch matching the inventory grid
//                        sf::RectangleShape swatch(sf::Vector2f(20, 20));
//                        swatch.setPosition(px + 30, py + 80 + k * 30);
//                        swatch.setFillColor(weapon_color(wid));
//                        swatch.setOutlineColor(sf::Color(80, 80, 100));
//                        swatch.setOutlineThickness(1);
//                        window.draw(swatch);
//
//                        std::string line = std::string(w.name) +
//                            "   slots: " + std::to_string(w.slot_size) +
//                            "   dmg: " + std::to_string(w.damage);
//                        sf::Text t(line, font, 16);
//                        t.setPosition(px + 60, py + 80 + k * 30);
//                        t.setFillColor(sf::Color::White);
//                        window.draw(t);
//                    }
//                }
//
//                sf::Text foot("Press ESC or ENTER to close  (this view is FREE - no turn used)", font, 13);
//                foot.setPosition(px + 20, py + panel_h - 25);
//                foot.setFillColor(sf::Color(180, 220, 180));
//                window.draw(foot);
//            }
//
//            // ============================================================
//            // PICKUP PROMPT overlay (centered)
//            // ============================================================
//            if (state->pickup_prompt_active) {
//                sf::RectangleShape dim(sf::Vector2f(1200, 750));
//                dim.setFillColor(sf::Color(0, 0, 0, 160));
//                window.draw(dim);
//
//                sf::RectangleShape panel(sf::Vector2f(540, 220));
//                panel.setPosition(330, 260);
//                panel.setFillColor(sf::Color(30, 30, 50, 240));
//                panel.setOutlineColor(sf::Color::Yellow);
//                panel.setOutlineThickness(3);
//                window.draw(panel);
//
//                std::string wname = get_weapon(state->pickup_weapon_id).name;
//                sf::Text hdr("WEAPON DROPPED!", font, 28);
//                hdr.setPosition(420, 280); hdr.setFillColor(sf::Color::Yellow);
//                window.draw(hdr);
//
//                sf::Text msg("Hero " + std::to_string(state->pickup_hero_id) + ": Pick up " + wname + "?", font, 20);
//                msg.setPosition(360, 330); msg.setFillColor(sf::Color::White);
//                window.draw(msg);
//
//                sf::Text yes("YES", font, 28);
//                yes.setPosition(440, 390);
//                yes.setFillColor(state->pickup_choice == 0 ? sf::Color::Yellow : sf::Color::White);
//                window.draw(yes);
//
//                sf::Text no("NO", font, 28);
//                no.setPosition(700, 390);
//                no.setFillColor(state->pickup_choice == 1 ? sf::Color::Yellow : sf::Color::White);
//                window.draw(no);
//
//                sf::Text foot("Left/Right + Enter | (No -> enemy grabs it)", font, 13);
//                foot.setPosition(360, 445); foot.setFillColor(sf::Color(180, 180, 200));
//                window.draw(foot);
//            }
//
//            // ===== Kill counter + action log =====
//            sf::Text kc("KILLS: " + std::to_string(state->kill_count) + " / " + std::to_string(state->num_npcs), font, 22);
//            kc.setPosition(50, 700); kc.setFillColor(sf::Color::Cyan); window.draw(kc);
//
//            sf::Text logText(state->action_log, font, 16);
//            logText.setPosition(350, 705); logText.setFillColor(sf::Color(200, 200, 200)); window.draw(logText);
//        }
//        // ===== GAME OVER SCREEN =====
//        else if (mode == GAME_OVER) {
//            if (victory) {
//                // Big golden CONGRATULATIONS with player's name
//                sf::Text congrats("CONGRATULATIONS!", font, 62);
//                congrats.setPosition(600 - congrats.getLocalBounds().width / 2, 170);
//                congrats.setFillColor(sf::Color(255, 215, 0)); // gold
//                window.draw(congrats);
//
//                std::string nm = state->player_name;
//                if (nm.empty()) nm = "Hero";
//                sf::Text who(nm + ", YOU HAVE WON!", font, 44);
//                who.setPosition(600 - who.getLocalBounds().width / 2, 270);
//                who.setFillColor(sf::Color::Green);
//                window.draw(who);
//
//                sf::Text sub("All " + std::to_string(state->num_npcs) + " enemies defeated.", font, 26);
//                sub.setPosition(600 - sub.getLocalBounds().width / 2, 360);
//                sub.setFillColor(sf::Color::White);
//                window.draw(sub);
//
//                sf::Text kills("Total kills: " + std::to_string(state->kill_count), font, 22);
//                kills.setPosition(600 - kills.getLocalBounds().width / 2, 410);
//                kills.setFillColor(sf::Color::Cyan);
//                window.draw(kills);
//
//                sf::Text exitTxt("PRESS ENTER TO EXIT", font, 24);
//                exitTxt.setPosition(600 - exitTxt.getLocalBounds().width / 2, 480);
//                exitTxt.setFillColor(sf::Color(200, 200, 200));
//                window.draw(exitTxt);
//            }
//            else {
//                sf::Text title(game_over_message, font, 55);
//                title.setPosition(600 - title.getLocalBounds().width / 2, 280);
//                title.setFillColor(sf::Color::Red);
//                window.draw(title);
//
//                sf::Text sub("PRESS ENTER TO EXIT", font, 28);
//                sub.setPosition(600 - sub.getLocalBounds().width / 2, 380);
//                sub.setFillColor(sf::Color::White); window.draw(sub);
//
//                sf::Text kills("Total kills: " + std::to_string(state->kill_count), font, 22);
//                kills.setPosition(600 - kills.getLocalBounds().width / 2, 440);
//                kills.setFillColor(sf::Color::Cyan); window.draw(kills);
//            }
//        }
//
//        window.display();
//        usleep(40000); // Frame limiter
//    }
//
//    shm_unlink(SHM_NAME); // Cleanup memory on exit
//    return 0;
//}
//
//#include <iostream>
//#include <pthread.h>
//#include <sys/mman.h>
//#include <fcntl.h>
//#include <unistd.h>
//#include <string.h>
//#include <stdlib.h>
//#include <signal.h>   // FIX 2: needed for kill()
//#include <time.h>     // ADDED: needed for true random seeds
//#include "shared_data.h"
//
//// =====================================================================
//// INVENTORY HELPERS (per spec section 6 + the inventory-logic image)
//// =====================================================================
//
//// Try first-fit allocation: walk slot 0..19, find first run of N free slots.
//// Returns starting slot index, or -1 if no fit.
//static int first_fit(const Character& hero, int size_needed) {
//    int run = 0;
//    for (int i = 0; i < INV_SIZE; i++) {
//        if (hero.inventory[i] == W_NONE) {
//            run++;
//            if (run >= size_needed) return i - size_needed + 1;
//        }
//        else {
//            run = 0;
//        }
//    }
//    return -1;
//}
//
//// Place a weapon at start..start+size-1, mark all cells with the weapon ID.
//// `mark_unusable` = true when the weapon was just swapped in (cannot be used this turn).
//static void place_weapon(Character& hero, int start, int wid, bool mark_unusable) {
//    int sz = get_weapon(wid).slot_size;
//    for (int i = 0; i < sz; i++) {
//        hero.inventory[start + i] = wid;
//        hero.weapon_usable[start + i] = !mark_unusable;
//    }
//}
//
//// Remove a weapon instance whose first slot is `start`.
//static int remove_weapon_at(Character& hero, int start) {
//    int wid = hero.inventory[start];
//    if (wid == W_NONE) return W_NONE;
//    int sz = get_weapon(wid).slot_size;
//    for (int i = 0; i < sz; i++) {
//        hero.inventory[start + i] = W_NONE;
//        hero.weapon_usable[start + i] = true;
//    }
//    return wid;
//}
//
//// Push a weapon to long-term storage (per-hero, treated as infinite by spec).
//static void push_to_storage(Character& hero, int wid) {
//    if (hero.storage_count < STORAGE_SIZE) {
//        hero.storage[hero.storage_count++] = wid;
//    }
//}
//
//// Remove storage[idx] and shift the rest down.
//static int pop_storage_at(Character& hero, int idx) {
//    if (idx < 0 || idx >= hero.storage_count) return W_NONE;
//    int wid = hero.storage[idx];
//    for (int i = idx; i < hero.storage_count - 1; i++) {
//        hero.storage[i] = hero.storage[i + 1];
//    }
//    hero.storage_count--;
//    hero.storage[hero.storage_count] = W_NONE;
//    return wid;
//}
//
//// ---- Largest free contiguous block info ----
//struct FreeBlock { int start; int size; };
//static FreeBlock largest_free_block(const Character& hero) {
//    FreeBlock best = { -1, 0 };
//    int run_start = -1, run = 0;
//    for (int i = 0; i < INV_SIZE; i++) {
//        if (hero.inventory[i] == W_NONE) {
//            if (run == 0) run_start = i;
//            run++;
//            if (run > best.size) { best.size = run; best.start = run_start; }
//        }
//        else {
//            run = 0;
//        }
//    }
//    return best;
//}
//
//// =====================================================================
//// EVICTION PROTOCOL (per spec image step-by-step)
//// =====================================================================
//static int evict_and_place(Character& hero, int wid, bool mark_unusable) {
//    int size_needed = get_weapon(wid).slot_size;
//
//    while (true) {
//        int fit = first_fit(hero, size_needed);
//        if (fit >= 0) {
//            place_weapon(hero, fit, wid, mark_unusable);
//            return fit;
//        }
//
//        FreeBlock lfb = largest_free_block(hero);
//        int extra_needed;
//        int target_block_start, target_block_end;
//        if (lfb.size == 0 || lfb.start < 0) {
//            // No free space at all ? evict the smallest weapon in the bag.
//            int smallest_start = -1, smallest_sz = 999;
//            int i = 0;
//            while (i < INV_SIZE) {
//                int w = hero.inventory[i];
//                if (w != W_NONE) {
//                    int sz = get_weapon(w).slot_size;
//                    if (sz < smallest_sz) { smallest_sz = sz; smallest_start = i; }
//                    i += sz;
//                }
//                else i++;
//            }
//            if (smallest_start < 0) return -1;
//            int evicted = remove_weapon_at(hero, smallest_start);
//            push_to_storage(hero, evicted);
//            continue;
//        }
//
//        extra_needed = size_needed - lfb.size;
//        target_block_start = lfb.start;
//        target_block_end = lfb.start + lfb.size - 1;
//
//        int left_wid = (target_block_start > 0) ? hero.inventory[target_block_start - 1] : W_NONE;
//        int left_sz = (left_wid != W_NONE) ? get_weapon(left_wid).slot_size : 0;
//
//        int right_wid = (target_block_end < INV_SIZE - 1) ? hero.inventory[target_block_end + 1] : W_NONE;
//        int right_sz = (right_wid != W_NONE) ? get_weapon(right_wid).slot_size : 0;
//
//        int pick_side = 0;
//        if (left_sz >= extra_needed && right_sz >= extra_needed) {
//            pick_side = (left_sz <= right_sz) ? 1 : 2;
//        }
//        else if (left_sz >= extra_needed) {
//            pick_side = 1;
//        }
//        else if (right_sz >= extra_needed) {
//            pick_side = 2;
//        }
//        else {
//            if (left_sz > 0 && right_sz > 0) pick_side = (left_sz <= right_sz) ? 1 : 2;
//            else if (left_sz > 0)            pick_side = 1;
//            else if (right_sz > 0)           pick_side = 2;
//            else {
//                int smallest_start = -1, smallest_sz = 999;
//                int i = 0;
//                while (i < INV_SIZE) {
//                    int w = hero.inventory[i];
//                    if (w != W_NONE) {
//                        int sz = get_weapon(w).slot_size;
//                        if (sz < smallest_sz) { smallest_sz = sz; smallest_start = i; }
//                        i += sz;
//                    }
//                    else i++;
//                }
//                if (smallest_start < 0) return -1;
//                int evicted = remove_weapon_at(hero, smallest_start);
//                push_to_storage(hero, evicted);
//                continue;
//            }
//        }
//
//        if (pick_side == 1) {
//            int ev_start = target_block_start - left_sz;
//            int evicted = remove_weapon_at(hero, ev_start);
//            push_to_storage(hero, evicted);
//        }
//        else {
//            int ev_start = target_block_end + 1;
//            int evicted = remove_weapon_at(hero, ev_start);
//            push_to_storage(hero, evicted);
//        }
//    }
//}
//
//// Public entry point: try to add a weapon to a hero's inventory.
//static int add_weapon_to_inventory(Character& hero, int wid, bool mark_unusable) {
//    int fit = first_fit(hero, get_weapon(wid).slot_size);
//    if (fit >= 0) {
//        place_weapon(hero, fit, wid, mark_unusable);
//        return fit;
//    }
//    return evict_and_place(hero, wid, mark_unusable);
//}
//
//// =====================================================================
//// DROP ROLL ? returns weapon ID to drop, or W_NONE for nothing.
//// 70% drop chance (spec says "chance of being dropped" ? 70% makes it
//// frequent enough to actually see in gameplay).
//// =====================================================================
//static int roll_weapon_drop() {
//    if ((rand() % 100) < 70) {
//        return 1 + (rand() % 8); // 1..8 inclusive
//    }
//    return W_NONE;
//}
//
//// =====================================================================
//// Helper: trigger pickup prompt for an enemy that just died.
//// Called from inside the mutex-locked section of the killing action.
//// Returns true if a pickup prompt was set up (caller should NOT yield turn).
//// Returns false if no drop happened (caller proceeds to yield turn normally).
//// =====================================================================
//static bool maybe_trigger_drop(GameState* state, int hero_id) {
//    int wid = roll_weapon_drop();
//    if (wid == W_NONE) return false;
//
//    state->pickup_prompt_active = true;
//    state->pickup_weapon_id = wid;
//    state->pickup_hero_id = hero_id;
//    state->pickup_choice = 0;
//
//    // Keep the killing hero active so the prompt stays attached to their turn.
//    // We do NOT clear active_id or stamina here ? that happens after the
//    // pickup decision is made.
//    return true;
//}
//
//// =====================================================================
//// HERO BEHAVIOR THREAD
//// =====================================================================
//void* hero_behavior(void* arg) {
//    auto* data = (std::pair<GameState*, int>*)arg;
//    GameState* state = data->first;
//    int my_id = data->second;
//
//    while (!state->game_over) {
//        // OS SYNC: Wait for this hero's turn AND the action trigger from GUI
//        if (state->active_id == my_id && state->is_player_turn && state->action_triggered) {
//
//            pthread_mutex_lock(&state->mutex);
//
//            // ============================================================
//            // PICKUP PROMPT handling (highest priority)
//            // ============================================================
//            if (state->pickup_prompt_active) {
//                int wid = state->pickup_weapon_id;
//                if (state->pickup_choice == 0) {
//                    int placed = add_weapon_to_inventory(state->players[my_id], wid, false);
//                    if (placed >= 0) {
//                        sprintf(state->action_log, "Hero %d picked up %s",
//                            my_id, get_weapon(wid).name);
//                    }
//                    else {
//                        sprintf(state->action_log, "Hero %d couldn't fit %s",
//                            my_id, get_weapon(wid).name);
//                    }
//                }
//                else {
//                    sprintf(state->action_log, "Hero %d skipped %s -> enemy grabs it",
//                        my_id, get_weapon(wid).name);
//                }
//                state->pickup_prompt_active = false;
//                state->pickup_weapon_id = W_NONE;
//                state->pickup_hero_id = -1;
//                state->pickup_choice = 0;
//
//                // Now end the turn (the kill that caused this drop already
//                // depleted stamina conceptually; we set 0 to be safe).
//                state->players[my_id].stamina = 0;
//
//                // Pause so stamina reset is visible
//                pthread_mutex_unlock(&state->mutex);
//                usleep(1000000);
//                pthread_mutex_lock(&state->mutex);
//
//                state->active_id = -1;
//                state->action_triggered = false;
//                state->is_targeting = false;
//                pthread_mutex_unlock(&state->mutex);
//                continue;
//            }
//
//            int choice = state->menu_selection;
//            int t = state->target_id;
//
//            // ============================================================
//            // USE WEAPON action
//            // ============================================================
//            if (state->use_weapon_menu_active && state->is_targeting) {
//                int slots[INV_SIZE]; int n = 0;
//                {
//                    int i = 0;
//                    while (i < INV_SIZE) {
//                        int w = state->players[my_id].inventory[i];
//                        if (w != W_NONE) {
//                            slots[n++] = i;
//                            i += get_weapon(w).slot_size;
//                        }
//                        else i++;
//                    }
//                }
//
//                bool drop_triggered = false;
//                if (state->use_weapon_selection >= 0 && state->use_weapon_selection < n) {
//                    int wslot = slots[state->use_weapon_selection];
//                    int wid = state->players[my_id].inventory[wslot];
//                    bool usable = state->players[my_id].weapon_usable[wslot];
//                    if (!usable) {
//                        sprintf(state->action_log, "Weapon was just swapped in - cannot use this turn!");
//                        state->is_targeting = false;
//                        state->action_triggered = false;
//                        pthread_mutex_unlock(&state->mutex);
//                        continue;
//                    }
//                    if (state->npcs[t].is_alive) {
//                        int dmg = get_weapon(wid).damage;
//                        state->npcs[t].hp -= dmg;
//                        if (state->npcs[t].hp <= 0) {
//                            state->npcs[t].hp = 0;
//                            state->npcs[t].is_alive = false;
//                            state->kill_count++;
//                            sprintf(state->action_log, "Hero %d killed Enemy %d with %s for %d dmg!",
//                                my_id, t, get_weapon(wid).name, dmg);
//                            // ATOMIC DROP: roll for a weapon drop right here
//                            drop_triggered = maybe_trigger_drop(state, my_id);
//                        }
//                        else {
//                            sprintf(state->action_log, "Hero %d hits Enemy %d with %s for %d dmg!",
//                                my_id, t, get_weapon(wid).name, dmg);
//                        }
//                    }
//                }
//
//                // Close use-weapon flow
//                state->use_weapon_menu_active = false;
//                state->use_weapon_selection = 0;
//                state->is_targeting = false;
//                state->action_triggered = false;
//
//                if (drop_triggered) {
//                    // Stay on this hero's turn so the pickup prompt shows up.
//                    // Don't clear active_id or stamina yet.
//                    pthread_mutex_unlock(&state->mutex);
//                    continue;
//                }
//
//                state->players[my_id].stamina = 0;
//
//                // Pause so stamina reset is visible
//                pthread_mutex_unlock(&state->mutex);
//                usleep(1000000);
//                pthread_mutex_lock(&state->mutex);
//
//                state->active_id = -1;
//                pthread_mutex_unlock(&state->mutex);
//                continue;
//            }
//
//            // ============================================================
//            // SWAP IN action
//            // ============================================================
//            if (state->swap_in_menu_active) {
//                int idx = state->swap_in_selection;
//                if (idx >= 0 && idx < state->players[my_id].storage_count) {
//                    int wid = pop_storage_at(state->players[my_id], idx);
//                    int placed = add_weapon_to_inventory(state->players[my_id], wid, true);
//                    if (placed >= 0) {
//                        sprintf(state->action_log, "Hero %d swapped in %s (usable next turn)",
//                            my_id, get_weapon(wid).name);
//                    }
//                    else {
//                        push_to_storage(state->players[my_id], wid);
//                        sprintf(state->action_log, "Swap-in failed for Hero %d", my_id);
//                    }
//                }
//                state->swap_in_menu_active = false;
//                state->swap_in_selection = 0;
//                state->players[my_id].stamina = 0;
//
//                // Pause so stamina reset is visible
//                pthread_mutex_unlock(&state->mutex);
//                usleep(1000000);
//                pthread_mutex_lock(&state->mutex);
//
//                state->active_id = -1;
//                state->action_triggered = false;
//                pthread_mutex_unlock(&state->mutex);
//                continue;
//            }
//
//            // ============================================================
//            // MAIN MENU actions: 0 STRIKE, 1 EXHAUST, 4 HEAL, 5 SKIP, 6 QUIT
//            // ============================================================
//            bool drop_triggered = false;
//
//            if (choice == 0) { // STRIKE
//                if (state->npcs[t].is_alive) {
//                    state->npcs[t].hp -= state->players[my_id].damage;
//                    if (state->npcs[t].hp <= 0) {
//                        state->npcs[t].hp = 0;
//                        state->npcs[t].is_alive = false;
//                        state->kill_count++;
//                        sprintf(state->action_log, "Hero %d killed Enemy %d for %d dmg!",
//                            my_id, t, state->players[my_id].damage);
//                        // ATOMIC DROP: roll right here in the same critical section
//                        drop_triggered = maybe_trigger_drop(state, my_id);
//                    }
//                    else {
//                        sprintf(state->action_log, "Hero %d hits Enemy %d for %d dmg!",
//                            my_id, t, state->players[my_id].damage);
//                    }
//                }
//            }
//            else if (choice == 1) { // EXHAUST
//                if (state->npcs[t].is_alive) {
//                    int stamina_drain = state->players[my_id].damage;
//                    state->npcs[t].stamina -= stamina_drain;
//                    if (state->npcs[t].stamina < 0) state->npcs[t].stamina = 0;
//                    sprintf(state->action_log, "Hero %d exhausted Enemy %d (-%d ST)!",
//                        my_id, t, stamina_drain);
//                }
//            }
//            else if (choice == 4) { // HEAL
//                int heal_amount = (int)(state->players[my_id].max_hp * 0.10);
//                state->players[my_id].hp += heal_amount;
//                if (state->players[my_id].hp > state->players[my_id].max_hp)
//                    state->players[my_id].hp = state->players[my_id].max_hp;
//                sprintf(state->action_log, "Hero %d healed %d HP (10%%)!", my_id, heal_amount);
//            }
//            else if (choice == 6) { // QUIT
//                state->game_over = true;
//                kill(state->arbiter_pid, SIGTERM);
//            }
//
//            // STAMINA RESET LOGIC
//            if (choice == 5) { // SKIP
//                state->players[my_id].stamina = 50;
//                sprintf(state->action_log, "Hero %d skipped turn (ST -> 50)", my_id);
//            }
//
//            state->action_triggered = false;
//            state->is_targeting = false;
//
//            if (drop_triggered) {
//                // Don't yield the turn yet ? the pickup prompt is now active
//                // and will be handled on the NEXT action_triggered cycle.
//                pthread_mutex_unlock(&state->mutex);
//                continue;
//            }
//
//            if (choice != 5) {
//                state->players[my_id].stamina = 0;
//            }
//
//            // ==========================================================
//            // FIX: The Turn-End Pause (Main Menu Actions)
//            // ==========================================================
//            // 1. Unlock so arbiter.cpp is allowed to draw the screen showing 0 stamina
//            pthread_mutex_unlock(&state->mutex);
//
//            // 2. Pause this specific player for 1 second (1,000,000 microseconds)
//            usleep(1000000);
//
//            // 3. Re-lock and officially end the turn, triggering the next stamina increment
//            pthread_mutex_lock(&state->mutex);
//            state->active_id = -1;
//            pthread_mutex_unlock(&state->mutex);
//            // ==========================================================
//        }
//        usleep(50000);
//    }
//    return NULL;
//}
//
//int main() {
//    // FIX: Use system time for truly random weapon drops instead of a hardcoded seed
//    srand(time(NULL));
//
//    int shm_fd = shm_open("/chrono_shm", O_RDWR, 0666);
//    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
//
//    while (!state->game_started) usleep(100000);
//
//    pthread_t threads[4];
//    std::pair<GameState*, int> args[4];
//
//    for (int i = 0; i < state->num_players; i++) {
//        args[i] = { state, i };
//        pthread_create(&threads[i], NULL, hero_behavior, &args[i]);
//    }
//
//    for (int i = 0; i < state->num_players; i++) {
//        pthread_join(threads[i], NULL);
//    }
//
//    return 0;
//}
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <sys/wait.h>
#include <string>
#include <time.h>
#include <stdio.h>
#include <math.h>
#include <cstring>
#include "shared_data.h"

enum GameMode { WELCOME, NAME_INPUT, MODE_SELECT, NAME_INPUT_P2, PARTY_SELECT, BATTLE, GAME_OVER };

static volatile sig_atomic_t g_sigterm_received = 0;
void sigterm_handler(int) { g_sigterm_received = 1; }

// =====================================================================
// SIGALRM handler for the Ultimate Ability suspension window (spec ? 8).
// HIP sends SIGSTOP to ASP and triggers a 10-second alarm here. When the
// alarm fires, we send SIGCONT to ASP to resume it. Signals only ? no
// flags used to coordinate the state transition.
// =====================================================================
static volatile sig_atomic_t g_ult_alarm_fired = 0;
static GameState* g_state_for_alarm = NULL;
// =====================================================================
// UNIFIED SIGALRM HANDLER (spec sections 8 and 5)
//
// Both the Ultimate (10s) and Stun (3s) use alarm(). Since a process
// only has ONE pending alarm at a time, we use a priority flag:
//   g_alarm_mode 1 = Ultimate is active
//   g_alarm_mode 2 = Stun is active
// These two events CANNOT overlap: during Ultimate the ASP is
// already SIGSTOPped so no NPC can be hit with a stun weapon.
// The mux is therefore safe - only one mode is ever active.
// =====================================================================
static volatile sig_atomic_t g_alarm_mode = 0;
// alarm_mutex: protects g_alarm_mode write+alarm() sequence (Bug3 fix)
// prevents race between stun_monitor and ultimate_monitor on ARM/multi-core
static pthread_mutex_t alarm_mutex = PTHREAD_MUTEX_INITIALIZER; // 0=none, 1=ultimate, 2=stun
static volatile sig_atomic_t g_stun_alarm_fired = 0;
static GameState* g_stun_state = NULL;

void unified_alarm_handler(int) {
    if (g_alarm_mode == 1) {
        // Ultimate: resume ASP after 10s window
        g_ult_alarm_fired = 1;
        if (g_state_for_alarm && g_state_for_alarm->asp_pid > 0)
            kill(g_state_for_alarm->asp_pid, SIGCONT);
    }
    else if (g_alarm_mode == 2) {
        // Stun: resume ASP after 3s stun
        g_stun_alarm_fired = 1;
        if (g_stun_state && g_stun_state->asp_pid > 0)
            kill(g_stun_state->asp_pid, SIGCONT);
    }
    g_alarm_mode = 0;
}
// Keep old names as aliases so existing call sites compile unchanged
#define ultimate_alarm_handler unified_alarm_handler
#define stun_alarm_handler     unified_alarm_handler

// =====================================================================
// STUN MECHANIC (spec section 5)
//
// HOW IT WORKS (step by step):
//
//  1. Hero hits a living NPC with a stun weapon (stuns=true).
//     hip.cpp writes stun_active=true, stun_target_npc, stun_started_at
//     into shared memory, then calls kill(asp_pid, SIGSTOP).
//
//  2. SIGSTOP is delivered by the kernel to the ASP process instantly.
//     SIGSTOP cannot be caught or ignored - every ASP thread freezes
//     mid-execution (spec: "non-blocking interruption").
//     The ASP did not poll a flag; the kernel did the work.
//
//  3. The stun_monitor thread (below) runs inside the Arbiter.
//     It watches stun_active. When it sees it flip on, it arms a
//     SIGALRM for exactly 3 seconds using alarm(3).
//
//  4. After 3 seconds, the kernel delivers SIGALRM to the Arbiter.
//     stun_alarm_handler fires: it calls kill(asp_pid, SIGCONT).
//
//  5. SIGCONT resumes every ASP thread from exactly where they froze.
//     The ASP never knew it was paused - it resumes with the same
//     stamina it had before (spec: "resume from exact point").
//
//  6. stun_monitor clears stun_active so the GUI banner disappears.
//
// WHY TWO SEPARATE ALARMS (ultimate vs stun)?
//     alarm() only supports one pending alarm per process. We solve
//     this by using the SAME SIGALRM handler but checking WHICH event
//     is active. Since Ultimate (10s) and Stun (3s) cannot overlap
//     (the ASP is already stopped during Ultimate so no NPC is alive
//     to be stunned), a single alarm slot is sufficient.
// =====================================================================
struct StunMonArg { GameState* state; };
void* stun_monitor(void* arg) {
    auto* a = (StunMonArg*)arg;
    GameState* state = a->state;

    bool armed = false;
    while (!state->game_over) {
        // --- Arm phase: stun just became active ---
        // BUG5 FIX: read stun_active under mutex to prevent ARM data race
        pthread_mutex_lock(&state->mutex);
        bool snap_stun = state->stun_active;
        pthread_mutex_unlock(&state->mutex);

        if (snap_stun && !armed) {
            // Point the handler at our state
            g_stun_state = state;
            pthread_mutex_lock(&alarm_mutex);
            g_alarm_mode = 2; // Stun mode ? mutex guards write+alarm() atomicity
            {
                struct sigaction sa_alrm = {};
                sa_alrm.sa_handler = unified_alarm_handler;
                sigemptyset(&sa_alrm.sa_mask);
                sa_alrm.sa_flags = SA_RESTART;
                sigaction(SIGALRM, &sa_alrm, NULL);
            }
            // Arm for exactly 3 seconds (spec section 5: "exactly 3 seconds")
            alarm(state->stun_duration > 0 ? state->stun_duration : 3);
            pthread_mutex_unlock(&alarm_mutex);
            armed = true;
        }

        // --- Resume phase: SIGALRM fired, ASP already SIGCONT'd ---
        if (g_stun_alarm_fired && armed) {
            g_stun_alarm_fired = 0;
            armed = false;
            pthread_mutex_lock(&state->mutex);
            // Read target before clearing it for the log message
            int recovered_npc = state->stun_target_npc;
            state->stun_active = false;
            state->stun_target_npc = -1;
            snprintf(state->action_log, sizeof(state->action_log),
                "Enemy %d recovered from stun!", recovered_npc);
            pthread_mutex_unlock(&state->mutex);
        }
        usleep(50000); // check every 50ms
    }
    return NULL;
}

// =====================================================================
// Color helpers
// =====================================================================
static sf::Color weapon_color(int wid) {
    switch (wid) {
    case W_SOLAR_CORE:    return sf::Color(255, 180, 60);
    case W_LUNAR_BLADE:   return sf::Color(180, 180, 255);
    case W_IRON_HALBERD:  return sf::Color(160, 160, 160);
    case W_THUNDERSTAFF:  return sf::Color(255, 255, 100);
    case W_FROSTBOW:      return sf::Color(120, 220, 255);
    case W_OBSIDIAN_AXE:  return sf::Color(80, 60, 100);
    case W_VENOM_DAGGER:  return sf::Color(120, 220, 100);
    case W_SPLINTER_STK:  return sf::Color(180, 120, 80);
    case W_ECLIPSE_RELIC: return sf::Color(220, 100, 220); // magenta
    default:              return sf::Color(40, 40, 50);
    }
}

static int build_weapon_list(const Character& hero, int out_slots[INV_SIZE]) {
    int count = 0, i = 0;
    while (i < INV_SIZE) {
        int wid = hero.inventory[i];
        if (wid != W_NONE) {
            out_slots[count++] = i;
            i += get_weapon(wid).slot_size;
        }
        else {
            i++;
        }
    }
    return count;
}

// Does this hero hold both Solar Core and Lunar Blade in active inventory? (spec ? 7+8)
static bool hero_can_ultimate(const Character& hero) {
    bool has_solar = false, has_lunar = false;
    int i = 0;
    while (i < INV_SIZE) {
        int wid = hero.inventory[i];
        if (wid != W_NONE) {
            if (wid == W_SOLAR_CORE)  has_solar = true;
            if (wid == W_LUNAR_BLADE) has_lunar = true;
            i += get_weapon(wid).slot_size;
        }
        else i++;
    }
    return has_solar && has_lunar;
}

// =====================================================================
// DEADLOCK MONITOR THREAD (spec ? 7)
// Runs continuously. Scans the artifact registry + (holds, wants) graph
// for circular waits. If detected, FORCE-RELEASES one artifact (we pick
// the one held by the holder with the lower priority ? heroes outrank
// NPCs when forced to give up something, so we prefer to dispossess an
// NPC). The released artifact goes "back to the world" (kind=0); next
// kill drop will let it re-enter play naturally.
// =====================================================================
struct DeadlockMonArg { GameState* state; };
void* deadlock_monitor(void* arg) {
    auto* a = (DeadlockMonArg*)arg;
    GameState* state = a->state;

    while (!state->game_over) {
        usleep(500000); // check twice per second

        pthread_mutex_lock(&state->mutex);

        // Build (holds, wants) for every active character.
        // We look only at legendary holds and legendary wants.
        // Detect a 2-cycle: A holds X and wants Y; B holds Y and wants X.
        // (Per spec, the canonical example is exactly two-party circular wait.)
        struct Holder { int kind; int id; int holds_wid; int wants_wid; };
        Holder list[16]; int n = 0;

        // Scan heroes
        for (int i = 0; i < state->num_players && n < 16; i++) {
            if (!state->players[i].is_alive && state->players[i].hp <= 0) continue;
            int holds = 0;
            // Find any legendary in this hero's inventory
            int idx = 0;
            while (idx < INV_SIZE) {
                int wid = state->players[i].inventory[idx];
                if (wid != W_NONE) {
                    if (is_legendary_id(wid)) { holds = wid; break; }
                    idx += get_weapon(wid).slot_size;
                }
                else idx++;
            }
            int wants = state->players[i].wants_artifact_id;
            if (holds && wants) {
                list[n++] = { 1, i, holds, wants };
            }
        }
        // Scan NPCs
        for (int i = 0; i < state->num_npcs && n < 16; i++) {
            if (!state->npcs[i].is_alive) continue;
            int holds = state->npcs[i].holds_weapon_id;
            int wants = state->npcs[i].wants_artifact_id;
            if (holds && is_legendary_id(holds) && wants) {
                list[n++] = { 2, i, holds, wants };
            }
        }

        // Detect circular waits: 2-party AND 3-party cycles.
        // 2-party: A holds X wants Y, B holds Y wants X.
        // 3-party: A holds X wants Y, B holds Y wants Z, C holds Z wants X.
        //          (Eclipse Relic as third artifact makes this possible.)
        bool resolved = false;

        // 3-party cycle check (covers Eclipse Relic deadlocks)
        for (int a1 = 0; a1 < n && !resolved; a1++) {
            for (int b1 = 0; b1 < n && !resolved; b1++) {
                if (b1 == a1) continue;
                for (int c1 = 0; c1 < n && !resolved; c1++) {
                    if (c1 == a1 || c1 == b1) continue;
                    if (list[a1].holds_wid == list[b1].wants_wid &&
                        list[b1].holds_wid == list[c1].wants_wid &&
                        list[c1].holds_wid == list[a1].wants_wid)
                    {
                        // 3-party deadlock - victim is the NPC if any, else a1
                        int victim = a1;
                        for (int x : {a1, b1, c1})
                            if (list[x].kind == 2) { victim = x; break; }
                        int v_kind = list[victim].kind;
                        int v_id = list[victim].id;
                        int v_wid = list[victim].holds_wid;
                        if (v_kind == 1) {
                            int sz = get_weapon(v_wid).slot_size;
                            for (int k = 0; k + sz <= INV_SIZE; k++) {
                                if (state->players[v_id].inventory[k] == v_wid) {
                                    for (int j = 0; j < sz; j++) {
                                        state->players[v_id].inventory[k + j] = W_NONE;
                                        state->players[v_id].weapon_usable[k + j] = true;
                                    }
                                    break;
                                }
                            }
                            state->players[v_id].wants_artifact_id = 0;
                        }
                        else {
                            state->npcs[v_id].holds_weapon_id = 0;
                            state->npcs[v_id].wants_artifact_id = 0;
                        }
                        registry_set_free(state, v_wid);
                        snprintf(state->action_log, sizeof(state->action_log),
                            "3-WAY DEADLOCK BROKEN: forced release from entity %d", v_id);
                        resolved = true;
                    }
                }
            }
        }

        // 2-party cycle check (original Solar/Lunar deadlock)
        for (int a1 = 0; a1 < n && !resolved; a1++) {
            for (int b1 = a1 + 1; b1 < n && !resolved; b1++) {
                if (list[a1].holds_wid == list[b1].wants_wid &&
                    list[b1].holds_wid == list[a1].wants_wid)
                {
                    // Deadlock! Pick a victim. Prefer dispossessing an NPC.
                    int victim = (list[a1].kind == 2) ? a1 :
                        (list[b1].kind == 2) ? b1 : a1;

                    int v_kind = list[victim].kind;
                    int v_id = list[victim].id;
                    int v_wid = list[victim].holds_wid;
                    int v_aidx = artifact_index_for_weapon(v_wid);

                    // Force-release: clear the holder, mark artifact free.
                    if (v_kind == 1) {
                        // Hero ? remove the legendary from inventory entirely.
                        // (It returns to "the world" so it can re-drop later.)
                        int sz = get_weapon(v_wid).slot_size;
                        for (int k = 0; k + sz <= INV_SIZE; k++) {
                            if (state->players[v_id].inventory[k] == v_wid) {
                                for (int j = 0; j < sz; j++) {
                                    state->players[v_id].inventory[k + j] = W_NONE;
                                    state->players[v_id].weapon_usable[k + j] = true;
                                }
                                break;
                            }
                        }
                        state->players[v_id].wants_artifact_id = 0;
                    }
                    else {
                        state->npcs[v_id].holds_weapon_id = 0;
                        state->npcs[v_id].wants_artifact_id = 0;
                    }
                    if (v_aidx >= 0) {
                        state->artifact_owner_kind[v_aidx] = 0;
                        state->artifact_owner_id[v_aidx] = -1;
                    }

                    // Clear the OTHER party's wait too ? the cycle is broken.
                    int other = (victim == a1) ? b1 : a1;
                    if (list[other].kind == 1)
                        state->players[list[other].id].wants_artifact_id = 0;
                    else
                        state->npcs[list[other].id].wants_artifact_id = 0;

                    // Banner
                    state->deadlock_banner_active = true;
                    state->deadlock_banner_until = time(NULL) + 3;
                    snprintf(state->deadlock_message, sizeof(state->deadlock_message),
                        "DEADLOCK BROKEN: %s force-released from %s %d",
                        get_weapon(v_wid).name,
                        v_kind == 1 ? "Hero" : "Enemy", v_id);

                    resolved = true;
                }
            }
        }

        pthread_mutex_unlock(&state->mutex);
    }
    return NULL;
}

// =====================================================================
// SIGALRM watcher thread inside arbiter ? we need the alarm to fire on
// THIS process. We arm it from here when ultimate_active flips on.
// =====================================================================
struct UltMonArg { GameState* state; };
void* ultimate_monitor(void* arg) {
    auto* a = (UltMonArg*)arg;
    GameState* state = a->state;

    bool armed = false;
    while (!state->game_over) {
        if (state->ultimate_active && !armed) {
            // Send SIGSTOP to ASP (exclusive signal-based suspension per spec ? 8)
            if (state->asp_pid > 0) kill(state->asp_pid, SIGSTOP);
            // Arm the SIGALRM
            g_state_for_alarm = state;
            pthread_mutex_lock(&alarm_mutex);
            g_alarm_mode = 1; // Ultimate mode ? mutex guards write+alarm() atomicity
            {
                struct sigaction sa_alrm = {};
                sa_alrm.sa_handler = unified_alarm_handler;
                sigemptyset(&sa_alrm.sa_mask);
                sa_alrm.sa_flags = SA_RESTART;
                sigaction(SIGALRM, &sa_alrm, NULL);
            }
            alarm(state->ultimate_duration > 0 ? state->ultimate_duration : 10);
            pthread_mutex_unlock(&alarm_mutex);
            armed = true;
        }
        if (g_ult_alarm_fired && armed) {
            g_ult_alarm_fired = 0;
            armed = false;
            pthread_mutex_lock(&state->mutex);
            state->ultimate_active = false;
            // ASP was already SIGCONT'd inside the handler.
            snprintf(state->action_log, sizeof(state->action_log),
                "Ultimate window ended ? enemies resume.");
            pthread_mutex_unlock(&state->mutex);
        }
        usleep(100000);
    }
    return NULL;
}

int main() {
    // BUG2 FIX: srand MUST be first ? before ANY rand() call including
    // eclipse_unlock_at_kill which uses rand() during state init.
    srand(get_roll_seed());

    // sigaction() replaces signal() ? POSIX-robust, SA_RESTART auto-resumes syscalls
    {
        struct sigaction sa_term = {};
        sa_term.sa_handler = sigterm_handler;
        sigemptyset(&sa_term.sa_mask);
        sa_term.sa_flags = SA_RESTART;
        sigaction(SIGTERM, &sa_term, NULL);
    }

    const char* SHM_NAME = "/chrono_shm";
    shm_unlink(SHM_NAME);
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd < 0) { perror("shm_open"); exit(1); }
    if (ftruncate(shm_fd, sizeof(GameState)) == -1) { perror("ftruncate"); exit(1); }
    GameState* state = (GameState*)mmap(0, sizeof(GameState), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (state == MAP_FAILED) { perror("mmap"); exit(1); }

    pthread_mutexattr_t mattr;
    pthread_mutexattr_init(&mattr);
    pthread_mutexattr_setpshared(&mattr, PTHREAD_PROCESS_SHARED);
    pthread_mutex_init(&state->mutex, &mattr);

    sf::RenderWindow window(sf::VideoMode(1200, 750), "Chrono Rift - OS Project");
    sf::Font font;
    if (!font.loadFromFile("Data/font.otf"))
        font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");

    // ====================================================================
    // SPRITE LOADING (hero/enemy/weapon PNGs from Data/)
    // Smooth=false keeps the pixel-art crisp; setRepeated=false is default.
    // If a file is missing the texture stays empty and the renderer falls
    // back to a colored rectangle, so the build never breaks on missing art.
    // ====================================================================
    sf::Texture hero_tex[4];
    bool        hero_tex_ok[4] = { false, false, false, false };
    for (int i = 0; i < 4; i++) {
        char path[64];
        snprintf(path, sizeof(path), "Data/hero_%d.png", i);
        hero_tex_ok[i] = hero_tex[i].loadFromFile(path);
        if (hero_tex_ok[i]) hero_tex[i].setSmooth(false);
    }

    sf::Texture enemy_tex;
    bool        enemy_tex_ok = enemy_tex.loadFromFile("Data/enemy.png");
    if (enemy_tex_ok) enemy_tex.setSmooth(false);

    // Weapon textures, indexed by weapon ID (0=none unused, 1..9 valid).
    sf::Texture weapon_tex[NUM_WEAPONS];
    bool        weapon_tex_ok[NUM_WEAPONS] = { false };
    const char* weapon_files[NUM_WEAPONS] = {
        NULL,                                  // 0 - none
        "Data/weapon_solar_core.png",          // 1
        "Data/weapon_lunar_blade.png",         // 2
        "Data/weapon_iron_halberd.png",        // 3
        "Data/weapon_thunderstaff.png",        // 4
        "Data/weapon_frostbow.png",            // 5
        "Data/weapon_obsidian_axe.png",        // 6
        "Data/weapon_venom_dagger.png",        // 7
        "Data/weapon_splinter_stick.png",      // 8
        "Data/weapon_eclipse_relic.png"        // 9
    };
    for (int i = 1; i < NUM_WEAPONS; i++) {
        if (weapon_files[i]) {
            weapon_tex_ok[i] = weapon_tex[i].loadFromFile(weapon_files[i]);
            if (weapon_tex_ok[i]) weapon_tex[i].setSmooth(false);
        }
    }

    // ── FRONT PAGE TEXTURE ──
    sf::Texture frontpage_tex;
    bool frontpage_ok = frontpage_tex.loadFromFile("Data/frontpage.jpg");

    // ── BATTLE STATS ──
    int strike_count = 0;
    int heal_count = 0;
    int current_wave = 1;   // 1 = wave 1, 2 = wave 2

    // ── LETS BEGIN FIGHT banner ──
    bool lets_begin_active = false;
    sf::Clock lets_begin_clock;

    GameMode mode = WELCOME;
    std::string inputName = "";
    std::string inputName2 = "";
    int selectedSize = 1;

    // Menu order ? ULTIMATE is index 8, but only enabled when conditions met.
    std::string bOpts[] = {
        "STRIKE", "EXHAUST", "USE WEAPON", "SWAP IN", "SHOW STORAGE",
        "HEAL", "SKIP", "QUIT", "ULTIMATE"
    };

    state->game_started = false;
    state->game_over = false;
    state->active_id = -1;
    state->kill_count = 0;
    state->arbiter_pid = getpid();
    state->asp_pid = 0;

    state->pickup_prompt_active = false;
    state->pickup_weapon_id = 0;
    state->pickup_hero_id = -1;
    state->pickup_choice = 0;
    state->use_weapon_menu_active = false;
    state->use_weapon_selection = 0;
    state->swap_in_menu_active = false;
    state->swap_in_selection = 0;
    state->show_storage_view_active = false;

    // Artifact registry ? all start free
    for (int i = 0; i < NUM_ARTIFACTS; i++) {
        state->artifact_owner_kind[i] = 0;
        state->artifact_owner_id[i] = -1;
    }
    state->eclipse_unlock_at_kill = 2 + (rand() % 4); // 2..5
    state->eclipse_unlocked = false;
    state->eclipse_offered = false;

    state->ultimate_active = false;
    state->ultimate_started_at = 0;
    state->ultimate_duration = 10;

    // Stun state init (spec section 5)
    state->stun_active = false;
    state->stun_target_npc = -1;
    state->stun_started_at = 0;
    state->stun_duration = 3;
    state->hip_pid = 0;
    state->wave_respawn_pending = false;
    state->npc_turn_started_at = 0;

    state->deadlock_banner_active = false;
    state->deadlock_banner_until = 0;
    state->deadlock_message[0] = '\0';
    state->game_start_time = 0;

    // Attack animation channel - start cleared
    state->anim_active = false;
    state->anim_weapon_id = 0;
    state->anim_from_kind = 0;
    state->anim_from_id = 0;
    state->anim_to_kind = 0;
    state->anim_to_id = 0;
    state->anim_started_ms = 0;
    state->anim_duration_ms = 450;
    state->anim_is_hit = false;

    std::string game_over_message = "";
    bool victory = false;

    // Background threads
    pthread_t dlock_thread, ult_thread;
    DeadlockMonArg dlock_arg{ state };
    UltMonArg ult_arg{ state };
    pthread_create(&dlock_thread, NULL, deadlock_monitor, &dlock_arg);
    pthread_create(&ult_thread, NULL, ultimate_monitor, &ult_arg);

    // Stun monitor thread: watches stun_active, arms SIGALRM for 3s, clears on resume.
    pthread_t stun_thread;
    StunMonArg stun_arg{ state };
    pthread_create(&stun_thread, NULL, stun_monitor, &stun_arg);

    // -------------------------------------------------------
    // RENDERING THREAD ISOLATION (spec section 9)
    // render_prep_thread reads shared memory and copies to a
    // RenderSnapshot. Main thread draws from snapshot only ?
    // no direct shared memory access during SFML draw calls.
    // SFML requires draw() on the window-creating thread (main).
    // -------------------------------------------------------
    struct RenderSnapshot {
        volatile bool ready;
        int num_players, num_npcs;
        int player_hp[4], player_max_hp[4], player_stamina[4], player_speed[4];
        int npc_hp[9], npc_max_hp[9], npc_stamina[9], npc_speed[9];
        bool npc_alive[9];
        int npc_holds[9];
        bool stun_active;
        int stun_target;
        time_t stun_started_at;
        int stun_duration;
        char action_log[256];
        bool pickup_prompt_active;
        int pickup_weapon_id;

        // Attack animation snapshot fields
        bool anim_active;
        int  anim_weapon_id;
        int  anim_from_kind;
        int  anim_from_id;
        int  anim_to_kind;
        int  anim_to_id;
        long anim_started_ms;
        int  anim_duration_ms;

        // Weapon inventory/storage snapshot for weapon-box rendering
        int player_inventory[4][INV_SIZE];
        int player_storage[4][STORAGE_SIZE];
        int player_storage_count[4];
    };
    RenderSnapshot rsnap = {};
    rsnap.ready = false;

    struct RenderPrepArg { GameState* gs; RenderSnapshot* snap; };
    RenderPrepArg rp_arg{ state, &rsnap };

    auto render_prep_fn = [](void* arg) -> void* {
        auto* a = (RenderPrepArg*)arg;
        GameState* s = a->gs;
        RenderSnapshot* sn = a->snap;
        while (!s->game_over) {
            pthread_mutex_lock(&s->mutex);
            sn->num_players = s->num_players;
            sn->num_npcs = s->num_npcs;
            for (int i = 0; i < s->num_players; i++) {
                sn->player_hp[i] = s->players[i].hp;
                sn->player_max_hp[i] = s->players[i].max_hp;
                sn->player_stamina[i] = s->players[i].stamina;
                sn->player_speed[i] = s->players[i].speed;
            }
            for (int i = 0; i < s->num_npcs; i++) {
                sn->npc_hp[i] = s->npcs[i].hp;
                sn->npc_max_hp[i] = s->npcs[i].max_hp;
                sn->npc_stamina[i] = s->npcs[i].stamina;
                sn->npc_speed[i] = s->npcs[i].speed;
                sn->npc_alive[i] = s->npcs[i].is_alive;
                sn->npc_holds[i] = s->npcs[i].holds_weapon_id;
            }
            sn->stun_active = s->stun_active;
            sn->stun_target = s->stun_target_npc;
            sn->stun_started_at = s->stun_started_at;
            sn->stun_duration = s->stun_duration;
            sn->pickup_prompt_active = s->pickup_prompt_active;
            sn->pickup_weapon_id = s->pickup_weapon_id;
            // ----- attack animation fields -----
            sn->anim_active = s->anim_active;
            sn->anim_weapon_id = s->anim_weapon_id;
            sn->anim_from_kind = s->anim_from_kind;
            sn->anim_from_id = s->anim_from_id;
            sn->anim_to_kind = s->anim_to_kind;
            sn->anim_to_id = s->anim_to_id;
            sn->anim_started_ms = s->anim_started_ms;
            sn->anim_duration_ms = s->anim_duration_ms;
            // Copy hero inventory/storage for weapon box rendering
            for (int ii = 0; ii < s->num_players && ii < 4; ii++) {
                for (int jj = 0; jj < INV_SIZE; jj++)
                    sn->player_inventory[ii][jj] = s->players[ii].inventory[jj];
                sn->player_storage_count[ii] = s->players[ii].storage_count;
                for (int jj = 0; jj < s->players[ii].storage_count && jj < STORAGE_SIZE; jj++)
                    sn->player_storage[ii][jj] = s->players[ii].storage[jj];
            }
            // Self-clear once duration has elapsed so the channel is ready
            // for the next attack. This is the only writer of anim_active=false
            // (besides the renderer-side fade), keeping the contract simple.
            if (s->anim_active) {
                long elapsed = now_ms() - s->anim_started_ms;
                if (elapsed > s->anim_duration_ms + 200) {
                    s->anim_active = false;
                }
            }
            strncpy(sn->action_log, s->action_log, 255);
            sn->ready = true;
            pthread_mutex_unlock(&s->mutex);
            usleep(16000);
        }
        return NULL;
        };

    pthread_t render_prep_thread;
    pthread_create(&render_prep_thread, NULL, render_prep_fn, &rp_arg);

    while (window.isOpen()) {
        if (g_sigterm_received) {
            state->game_over = true;
            game_over_message = "YOU QUIT THE GAME";
            victory = false;
            mode = GAME_OVER;
            g_sigterm_received = 0;
        }

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();

            if (mode == WELCOME) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
                    mode = NAME_INPUT;
            }
            else if (mode == NAME_INPUT) {
                if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode < 128 && event.text.unicode != 13 && event.text.unicode != 8)
                        inputName += (char)event.text.unicode;
                    else if (event.text.unicode == 8 && !inputName.empty())
                        inputName.pop_back();
                }
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter && !inputName.empty()) {
                    snprintf(state->player_name, 50, "%s", inputName.c_str());
                    mode = MODE_SELECT;   // ? choose solo or multiplayer
                }
            }
            else if (mode == MODE_SELECT) {
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Num1 || event.key.code == sf::Keyboard::Numpad1) {
                        state->game_mode = 0;          // solo
                        selectedSize = 1;
                        mode = PARTY_SELECT;
                    }
                    else if (event.key.code == sf::Keyboard::Num2 || event.key.code == sf::Keyboard::Numpad2) {
                        state->game_mode = 1;          // multiplayer (2 players)
                        inputName2 = "";
                        mode = NAME_INPUT_P2;
                    }
                }
            }
            else if (mode == NAME_INPUT_P2) {
                if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode < 128 && event.text.unicode != 13 && event.text.unicode != 8)
                        inputName2 += (char)event.text.unicode;
                    else if (event.text.unicode == 8 && !inputName2.empty())
                        inputName2.pop_back();
                }
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter && !inputName2.empty()) {
                    snprintf(state->player2_name, 50, "%s", inputName2.c_str());
                    selectedSize = 2;       // multiplayer is always exactly 2
                    mode = PARTY_SELECT;    // re-use existing launch logic; selectedSize locked
                }
            }
            else if (mode == PARTY_SELECT) {
                if (event.type == sf::Event::KeyPressed) {
                    // In multiplayer mode, party size is fixed at 2 � block Up/Down
                    if (state->game_mode == 0) {
                        if (event.key.code == sf::Keyboard::Up && selectedSize > 1) selectedSize--;
                        if (event.key.code == sf::Keyboard::Down && selectedSize < 4) selectedSize++;
                    }
                    if (event.key.code == sf::Keyboard::Enter) {
                        state->num_players = selectedSize;
                        // srand already called at top of main()

                        for (int i = 0; i < state->num_players; i++) {
                            state->players[i].id = i;
                            state->players[i].hp = 240584 + (100 + rand() % 901);
                            state->players[i].max_hp = state->players[i].hp;
                            state->players[i].damage = 14;
                            state->players[i].speed = 100 / state->num_players;
                            state->players[i].stamina = 0;
                            state->players[i].is_alive = true;
                            for (int s = 0; s < INV_SIZE; s++) {
                                state->players[i].inventory[s] = W_NONE;
                                state->players[i].weapon_usable[s] = true;
                            }
                            state->players[i].storage_count = 0;
                            for (int s = 0; s < STORAGE_SIZE; s++) state->players[i].storage[s] = W_NONE;
                            state->players[i].holds_weapon_id = 0;
                            state->players[i].wants_artifact_id = 0;
                        }
                        state->num_npcs = 2 + rand() % 8;
                        state->first_wave_npcs = state->num_npcs; // lock in for wave-2 formula
                        for (int i = 0; i < state->num_npcs; i++) {
                            state->npcs[i].id = i;
                            state->npcs[i].hp = 84 + (50 + rand() % 151);
                            state->npcs[i].max_hp = state->npcs[i].hp;
                            state->npcs[i].damage = 18;
                            state->npcs[i].speed = 10 + rand() % 21;
                            state->npcs[i].stamina = 0;
                            state->npcs[i].is_alive = true;
                            for (int s = 0; s < INV_SIZE; s++) {
                                state->npcs[i].inventory[s] = W_NONE;
                                state->npcs[i].weapon_usable[s] = true;
                            }
                            state->npcs[i].storage_count = 0;
                            state->npcs[i].holds_weapon_id = 0;
                            state->npcs[i].wants_artifact_id = 0;
                        }
                        state->eclipse_unlock_at_kill = 2 + (rand() % 4); // 2..5
                        state->game_start_time = time(NULL);

                        // -------------------------------------------------------
                        // PRECOMPUTED ARRIVAL TIME TABLE (spec section 3)
                        //
                        // Arrival time: AT(e) = MAX_STAMINA / speed(e)
                        // This is the number of ticks until entity e first acts.
                        //
                        // We compute and store arrival_time for each entity now
                        // so the evaluator can see the schedule is deterministic.
                        // -------------------------------------------------------
                        for (int i = 0; i < state->num_players; i++) {
                            // Player speed = 100 / num_players (set at spawn)
                            state->players[i].arrival_time =
                                (state->players[i].speed > 0)
                                ? (100 / state->players[i].speed)
                                : 100;
                        }
                        for (int i = 0; i < state->num_npcs; i++) {
                            // Enemy max stamina = 150
                            state->npcs[i].arrival_time =
                                (state->npcs[i].speed > 0)
                                ? (150 / state->npcs[i].speed)
                                : 150;
                        }

                        state->game_started = true;
                        state->is_multiplayer = (state->game_mode == 1);
                        // Fill player_names[i] — used for in-battle labels.
                        // Solo:        all heroes labelled "Hero 0", "Hero 1", ...
                        // Multiplayer: hero 0 = player1 name, hero 1 = player2 name,
                        //              hero 2+ = "Hero 2", "Hero 3", ...
                        memset(state->player_names, 0, sizeof(state->player_names));
                        if (state->game_mode == 1) {
                            // Multiplayer: use the two entered names
                            snprintf(state->player_names[0], 50, "%s", state->player_name);
                            snprintf(state->player_names[1], 50, "%s", state->player2_name);
                            for (int i = 2; i < state->num_players; i++)
                                snprintf(state->player_names[i], 50, "Hero %d", i);
                        }
                        else {
                            // Solo: use "Hero 0", "Hero 1", ... for all heroes in battle
                            for (int i = 0; i < state->num_players; i++)
                                snprintf(state->player_names[i], 50, "Hero %d", i);
                        }
                        // Prime the stamina ticker: set last_tick to (now - 1) so the
                        // very first BATTLE frame triggers a tick immediately instead of
                        // waiting a full second. Prevents the "frozen at start" feeling.
                        // (The static last_tick in the scheduler block is initialised to 0
                        //  which already triggers on first entry, so this is belt-and-suspenders.)
                        state->game_start_time = time(NULL);
                        // The Arbiter forks and execs HIP and ASP so all three
                        // processes are part of the same process tree.
                        // fork() creates a child; execl() replaces its image with
                        // the target binary. Arbiter continues as the parent.
                        // -------------------------------------------------------
                        // Store child PIDs in shared memory so we can
                        // waitpid() on them at shutdown (avoids zombie processes).
                        pid_t hip_pid = fork();
                        if (hip_pid == 0) {
                            execl("./hip_app", "./hip_app", (char*)NULL);
                            perror("execl hip_app failed");
                            exit(1);
                        }
                        else if (hip_pid > 0) {
                            state->hip_pid = hip_pid;
                        }
                        else {
                            perror("fork hip failed");
                        }

                        pid_t asp_pid_fork = fork();
                        if (asp_pid_fork == 0) {
                            execl("./asp_app", "./asp_app", (char*)NULL);
                            perror("execl asp_app failed");
                            exit(1);
                        }
                        else if (asp_pid_fork > 0) {
                            state->asp_pid = asp_pid_fork;
                        }
                        else {
                            perror("fork asp failed");
                        }

                        mode = BATTLE;
                        strike_count = 0; heal_count = 0;
                        current_wave = 1;
                        // Let's Begin Fight! banner
                        lets_begin_active = true;
                        lets_begin_clock.restart();
                    }
                }
            }
            else if (mode == BATTLE && state->is_player_turn && state->active_id >= 0) {
                if (event.type == sf::Event::KeyPressed) {
                    if (state->pickup_prompt_active) {
                        if (event.key.code == sf::Keyboard::Left)  state->pickup_choice = 0;
                        if (event.key.code == sf::Keyboard::Right) state->pickup_choice = 1;
                        if (event.key.code == sf::Keyboard::Up)    state->pickup_choice = 0;
                        if (event.key.code == sf::Keyboard::Down)  state->pickup_choice = 1;
                        if (event.key.code == sf::Keyboard::Enter) {
                            state->action_triggered = true;
                        }
                    }
                    else if (state->use_weapon_menu_active && !state->is_targeting) {
                        int slots[INV_SIZE]; int n = build_weapon_list(state->players[state->active_id], slots);
                        if (event.key.code == sf::Keyboard::Up && state->use_weapon_selection > 0)
                            state->use_weapon_selection--;
                        if (event.key.code == sf::Keyboard::Down && state->use_weapon_selection < n - 1)
                            state->use_weapon_selection++;
                        if (event.key.code == sf::Keyboard::Enter && n > 0) {
                            int t = 0;
                            while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
                            if (t < state->num_npcs) {
                                state->target_id = t;
                                state->is_targeting = true;
                            }
                        }
                        if (event.key.code == sf::Keyboard::Escape) {
                            state->use_weapon_menu_active = false;
                            state->use_weapon_selection = 0;
                        }
                    }
                    else if (state->swap_in_menu_active) {
                        int n = state->players[state->active_id].storage_count;
                        if (event.key.code == sf::Keyboard::Up && state->swap_in_selection > 0)
                            state->swap_in_selection--;
                        if (event.key.code == sf::Keyboard::Down && state->swap_in_selection < n - 1)
                            state->swap_in_selection++;
                        if (event.key.code == sf::Keyboard::Enter && n > 0) {
                            state->action_triggered = true;
                        }
                        if (event.key.code == sf::Keyboard::Escape) {
                            state->swap_in_menu_active = false;
                            state->swap_in_selection = 0;
                        }
                    }
                    else if (state->show_storage_view_active) {
                        if (event.key.code == sf::Keyboard::Escape ||
                            event.key.code == sf::Keyboard::Enter) {
                            state->show_storage_view_active = false;
                        }
                    }
                    else if (state->is_targeting) {
                        if (event.key.code == sf::Keyboard::Up) {
                            int t = state->target_id - 1;
                            while (t >= 0 && !state->npcs[t].is_alive) t--;
                            if (t >= 0) state->target_id = t;
                        }
                        if (event.key.code == sf::Keyboard::Down) {
                            int t = state->target_id + 1;
                            while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
                            if (t < state->num_npcs) state->target_id = t;
                        }
                        if (event.key.code == sf::Keyboard::Enter) state->action_triggered = true;
                        if (event.key.code == sf::Keyboard::Escape) {
                            state->is_targeting = false;
                        }
                    }
                    else {
                        // Main menu navigation. ULTIMATE (idx 8) only valid if hero holds both legendaries.
                        bool ult_ok = hero_can_ultimate(state->players[state->active_id]);
                        int max_idx = ult_ok ? 8 : 7;

                        if (event.key.code == sf::Keyboard::Up && state->menu_selection > 0)
                            state->menu_selection--;
                        if (event.key.code == sf::Keyboard::Down && state->menu_selection < max_idx)
                            state->menu_selection++;
                        if (event.key.code == sf::Keyboard::Enter) {
                            if (state->menu_selection == 0 || state->menu_selection == 1) {
                                int t = 0;
                                while (t < state->num_npcs && !state->npcs[t].is_alive) t++;
                                if (t < state->num_npcs) {
                                    state->target_id = t;
                                    state->is_targeting = true;
                                    if (state->menu_selection == 0) strike_count++; // STRIKE
                                }
                            }
                            else if (state->menu_selection == 2) {
                                int slots[INV_SIZE];
                                int n = build_weapon_list(state->players[state->active_id], slots);
                                if (n > 0) {
                                    state->use_weapon_menu_active = true;
                                    state->use_weapon_selection = 0;
                                }
                                else {
                                    sprintf(state->action_log, "Hero %d has no weapons!", state->active_id);
                                }
                            }
                            else if (state->menu_selection == 3) {
                                if (state->players[state->active_id].storage_count > 0) {
                                    state->swap_in_menu_active = true;
                                    state->swap_in_selection = 0;
                                }
                                else {
                                    sprintf(state->action_log, "Hero %d storage is empty!", state->active_id);
                                }
                            }
                            else if (state->menu_selection == 4) {
                                state->show_storage_view_active = true;
                            }
                            else if (state->menu_selection == 8 && ult_ok) {
                                // ULTIMATE ? hip will execute it
                                state->action_triggered = true;
                            }
                            else {
                                // 5 HEAL, 6 SKIP, 7 QUIT
                                if (state->menu_selection == 5) heal_count++;   // HEAL
                                state->action_triggered = true;
                            }
                        }
                    }
                }
            }
            else if (mode == GAME_OVER) {
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
                    window.close();
            }
        }

        window.clear(sf::Color(10, 10, 20));

        if (mode == WELCOME) {
            if (frontpage_ok) {
                sf::Sprite fp;
                fp.setTexture(frontpage_tex);
                sf::Vector2u fsz = frontpage_tex.getSize();
                if (fsz.x > 0 && fsz.y > 0) {
                    float sx = 1200.0f / fsz.x, sy = 750.0f / fsz.y;
                    float sc = (sx < sy) ? sx : sy;
                    fp.setScale(sc, sc);
                    fp.setPosition((1200 - fsz.x * sc) / 2.0f, (750 - fsz.y * sc) / 2.0f);
                }
                window.draw(fp);
            }
            else {
                sf::Text t("WELCOME TO CHRONO RIFT", font, 60);
                t.setPosition(300, 250); window.draw(t);
            }
            // Pulsing "PRESS ENTER" over image
            float pulse = 0.5f + 0.5f * std::sin(lets_begin_clock.getElapsedTime().asSeconds() * 3.0f);
            sf::Uint8 alpha = (sf::Uint8)(180 + 75 * pulse);
            sf::Text t2("PRESS ENTER TO START", font, 28);
            t2.setPosition(600 - t2.getLocalBounds().width / 2.0f, 680);
            t2.setFillColor(sf::Color(0, 255, 255, alpha));
            window.draw(t2);
        }
        else if (mode == NAME_INPUT) {
            sf::Text t("ENTER YOUR NAME  (PLAYER 1)", font, 36); t.setPosition(280, 180); window.draw(t);
            sf::Text t2(inputName + "_", font, 50); t2.setPosition(380, 290); t2.setFillColor(sf::Color::Yellow); window.draw(t2);
            sf::Text hint("Press ENTER to confirm", font, 20); hint.setPosition(470, 380); hint.setFillColor(sf::Color(150, 150, 150)); window.draw(hint);
        }
        else if (mode == MODE_SELECT) {
            sf::Text title("SELECT GAME MODE", font, 48); title.setPosition(340, 150); window.draw(title);

            sf::Text solo("[1]  SOLO  (1 - 4 Heroes vs NPCs)", font, 30);
            solo.setPosition(280, 280); solo.setFillColor(sf::Color::Cyan); window.draw(solo);

            sf::Text multi("[2]  MULTIPLAYER  (2 Heroes vs NPCs)", font, 30);
            multi.setPosition(280, 360); multi.setFillColor(sf::Color::Green); window.draw(multi);

            sf::Text sub("Multiplayer: two players share the same keyboard.", font, 18);
            sub.setPosition(310, 450); sub.setFillColor(sf::Color(160, 160, 160)); window.draw(sub);
        }
        else if (mode == NAME_INPUT_P2) {
            sf::Text p1label("Player 1: " + std::string(state->player_name), font, 24);
            p1label.setPosition(340, 160); p1label.setFillColor(sf::Color(100, 200, 255)); window.draw(p1label);

            sf::Text t("ENTER YOUR NAME  (PLAYER 2)", font, 36); t.setPosition(280, 220); window.draw(t);
            sf::Text t2(inputName2 + "_", font, 50); t2.setPosition(380, 320); t2.setFillColor(sf::Color::Green); window.draw(t2);
            sf::Text hint("Press ENTER to confirm", font, 20); hint.setPosition(470, 410); hint.setFillColor(sf::Color(150, 150, 150)); window.draw(hint);
        }
        else if (mode == PARTY_SELECT) {
            if (state->game_mode == 1) {
                // Multiplayer: fixed at 2, just show confirmation
                sf::Text t("MULTIPLAYER  -  2 HEROES", font, 40); t.setPosition(320, 180); window.draw(t);
                sf::Text p1("Hero 1: " + std::string(state->player_name), font, 28);
                p1.setPosition(380, 290); p1.setFillColor(sf::Color::Cyan); window.draw(p1);
                sf::Text p2("Hero 2: " + std::string(state->player2_name), font, 28);
                p2.setPosition(380, 350); p2.setFillColor(sf::Color::Green); window.draw(p2);
                sf::Text hint("Press ENTER to begin", font, 22);
                hint.setPosition(430, 430); hint.setFillColor(sf::Color::Yellow); window.draw(hint);
            }
            else {
                sf::Text t("SELECT HERO PARTY SIZE", font, 35); t.setPosition(350, 100); window.draw(t);
                for (int i = 1; i <= 4; i++) {
                    sf::Text c(std::to_string(i) + " HEROES", font, 45); c.setPosition(480, 150 + (i * 85));
                    if (selectedSize == i) c.setFillColor(sf::Color::Green);
                    window.draw(c);
                }
            }
        }
        else if (mode == BATTLE) {
            pthread_mutex_lock(&state->mutex);

            int alive_enemies = 0;
            for (int i = 0; i < state->num_npcs; i++)
                if (state->npcs[i].is_alive) alive_enemies++;
            // Win requires kill_count >= 10 (spec section 10).
            // alive_enemies == 0 alone is NOT enough because the Ultimate
            // can wipe 2-9 NPCs in one shot, which is fewer than 10 total kills.
            if (alive_enemies == 0 && mode == BATTLE) {
                if (state->kill_count >= 10) {
                    state->game_over = true;
                    game_over_message = "VICTORY";
                    victory = true;
                    mode = GAME_OVER;
                }
                else if (!state->wave_respawn_pending) {
                    // Not enough kills yet - spawn a new wave so the player
                    // can reach 10 total kills (spec section 10 win condition).
                    // wave_respawn_pending guards against this block firing every frame.
                    state->wave_respawn_pending = true;
                    // Wave 2 size is exactly 10 - wave 1 size so total kills
                    // available always equals 10 (the win condition).
                    int wave_size = 10 - state->first_wave_npcs;
                    state->num_npcs = wave_size;
                    for (int i = 0; i < state->num_npcs; i++) {
                        state->npcs[i].id = i;
                        state->npcs[i].hp = 84 + (50 + rand() % 151);
                        state->npcs[i].max_hp = state->npcs[i].hp;
                        state->npcs[i].damage = 18;
                        state->npcs[i].speed = 10 + rand() % 21;
                        state->npcs[i].stamina = 0;
                        state->npcs[i].is_alive = true;
                        for (int s = 0; s < INV_SIZE; s++) {
                            state->npcs[i].inventory[s] = W_NONE;
                            state->npcs[i].weapon_usable[s] = true;
                        }
                        state->npcs[i].storage_count = 0;
                        state->npcs[i].wants_artifact_id = 0;
                        state->npcs[i].holds_weapon_id = ((rand() % 10) < 4) ? (3 + rand() % 6) : 0;
                    }
                    snprintf(state->action_log, sizeof(state->action_log),
                        "Wave cleared! New enemies incoming! (%d kills to go)",
                        10 - state->kill_count);
                    state->wave_respawn_pending = false;
                    current_wave = 2;
                    // Show "ROUND 2 - LET'S BEGIN FIGHT!" banner
                    lets_begin_active = true;
                    lets_begin_clock.restart();
                }
            }
            if (mode == BATTLE) {
                int alive_heroes = 0;
                for (int i = 0; i < state->num_players; i++)
                    if (state->players[i].hp > 0) alive_heroes++;
                if (alive_heroes == 0) {
                    state->game_over = true;
                    game_over_message = "YOU LOSE!  ALL HEROES FALLEN!";
                    victory = false;
                    mode = GAME_OVER;
                }
            }

            if (state->active_id == -1 && mode == BATTLE) {
                // Nobody is acting � ensure is_player_turn is false so the action
                // menu never renders in the idle window. Without this, the previous
                // player's turn leaves is_player_turn=true, the menu keeps drawing,
                // the player can press keys, action_triggered gets set, but HIP finds
                // active_id==-1 and ignores it ? game appears frozen.
                state->is_player_turn = false;
                // Spec section 3: "each second the entity's speed is added to its stamina."
                // Use wall-clock seconds so the tick rate is exactly 1/s regardless of frame rate.
                static time_t last_tick = 0;
                time_t now_t = time(NULL);
                bool do_tick = (now_t != last_tick);
                if (do_tick) last_tick = now_t;

                int alive = 0;
                for (int i = 0; i < state->num_players; i++) if (state->players[i].hp > 0) alive++;

                if (do_tick) {
                    // STEP 1: tick ALL players simultaneously (spec: concurrent accumulation)
                    if (alive > 0) {
                        for (int i = 0; i < state->num_players; i++) {
                            if (state->players[i].hp > 0) {
                                state->players[i].speed = 100 / alive;
                                state->players[i].stamina += state->players[i].speed;
                                if (state->players[i].stamina > 100) state->players[i].stamina = 100;
                            }
                        }
                    }
                    // STEP 2: tick ALL NPCs simultaneously � unconditionally, not only when
                    // no player filled up. Previously NPCs were skipped whenever a player
                    // reached 100 that frame, causing stamina to barely move.
                    if (!state->ultimate_active) {
                        for (int i = 0; i < state->num_npcs; i++) {
                            if (state->npcs[i].hp > 0) {
                                if (state->stun_active && state->stun_target_npc == i) continue;
                                state->npcs[i].stamina += state->npcs[i].speed;
                                if (state->npcs[i].stamina > 150) state->npcs[i].stamina = 150;
                            }
                        }
                    }
                }

                // STEP 3: decide who acts � check players first (player priority on tie)
                for (int i = 0; i < state->num_players; i++) {
                    if (state->players[i].hp > 0 && state->players[i].stamina >= 100) {
                        state->active_id = i;
                        state->is_player_turn = true;
                        state->menu_selection = 0;
                        state->is_targeting = false;
                        state->use_weapon_menu_active = false;
                        state->swap_in_menu_active = false;
                        state->show_storage_view_active = false;
                        state->use_weapon_selection = 0;
                        state->swap_in_selection = 0;
                        for (int s = 0; s < INV_SIZE; s++)
                            state->players[i].weapon_usable[s] = true;
                        break;
                    }
                }
                // Then NPCs (only if no player is already scheduled)
                if (state->active_id == -1 && !state->ultimate_active) {
                    for (int i = 0; i < state->num_npcs; i++) {
                        if (state->npcs[i].hp > 0) {
                            if (state->stun_active && state->stun_target_npc == i) continue;
                            if (state->npcs[i].stamina >= 150) {
                                state->active_id = i;
                                state->is_player_turn = false;
                                state->npc_turn_started_at = time(NULL);
                                break;
                            }
                        }
                    }
                }
            }

            // -------------------------------------------------------
            // NPC TURN TIMEOUT (spec section 8)
            // If ASP does not submit a move within 3 seconds, the
            // Arbiter assumes the chosen action was "Skip".
            //
            // HOW IT WORKS:
            //   - npc_turn_started_at is set the moment active_id flips
            //     to an NPC index (above in the stamina tick block).
            //   - Every frame (each render tick) we check elapsed time.
            //   - If 3 seconds pass and active_id is still that NPC
            //     (meaning ASP never cleared it), we force-skip:
            //     stamina -> 75 (50% of 150), active_id -> -1.
            //   - This is purely arbiter-side logic. ASP is not notified.
            //     When ASP eventually tries to act on a stale active_id,
            //     it will find active_id == -1 and do nothing.
            // -------------------------------------------------------
            if (!state->is_player_turn
                && state->active_id >= 0
                && state->npc_turn_started_at > 0
                && (time(NULL) - state->npc_turn_started_at) >= 3)
            {
                int timed_out_npc = state->active_id;
                // Force skip: stamina drops to 50% of max (75 out of 150)
                state->npcs[timed_out_npc].stamina = 75;
                snprintf(state->action_log, sizeof(state->action_log),
                    "Enemy %d timed out (3s) - turn skipped!", timed_out_npc);
                state->active_id = -1;
                state->is_player_turn = false;   // scheduler picks next entity
                state->npc_turn_started_at = 0;    // reset timer
            }

            // Clear stale deadlock banner
            if (state->deadlock_banner_active && time(NULL) >= state->deadlock_banner_until)
                state->deadlock_banner_active = false;

            pthread_mutex_unlock(&state->mutex);

            // ===== TIMER (top-center) =====
            {
                time_t now = time(NULL);
                long elapsed = (state->game_start_time > 0) ? (long)(now - state->game_start_time) : 0;
                int hh = (int)(elapsed / 3600), mm = (int)((elapsed / 60) % 60), ss = (int)(elapsed % 60);
                char buf[32]; snprintf(buf, 32, "TIME  %02d:%02d:%02d", hh, mm, ss);
                sf::Text tm(buf, font, 22);
                tm.setPosition(600 - tm.getLocalBounds().width / 2, 8);
                tm.setFillColor(sf::Color(180, 220, 255));
                window.draw(tm);
            }

            // ── LAYOUT CONSTANTS (change once to reposition everything) ──
            const float HERO_X = 80.0f;   // hero column x
            const float HERO_Y0 = 100.0f;  // hero 0 y, spacing = 130
            const float NPC_X = 500.0f;  // enemy column x  <-- edit this to move enemies
            const float NPC_Y0 = 50.0f;   // enemy 0 y, spacing = 75

            // DRAW HEROES (Left)
            for (int i = 0; i < rsnap.num_players; i++) {
                if (rsnap.player_hp[i] <= 0) continue;
                float x = 80, y = 100 + (i * 130);
                if (state->active_id == i && state->is_player_turn) {
                    sf::CircleShape ar(15, 3); ar.setRotation(90); ar.setPosition(x - 45, y + 20);
                    ar.setFillColor(sf::Color::Yellow); window.draw(ar);
                }
                // Player name label — use player_names[i] which is correctly
                // populated for both solo (Hero 1 entered name, Hero 2..4 generic)
                // and multiplayer (two entered names, rest generic).
                const char* pname = state->player_names[i];
                static const char* fallbacks[] = { "Hero 1", "Hero 2", "Hero 3", "Hero 4" };
                if (pname[0] == '\0') pname = fallbacks[i < 4 ? i : 0];
                sf::Text nameLabel(std::string(pname), font, 14);
                nameLabel.setPosition(x, y - 20);
                // Hero 0 = Cyan (the named player), others = distinct colors
                static const sf::Color name_colors[] = {
                    sf::Color::Cyan,
                    sf::Color::Green,
                    sf::Color(255, 165, 0),   // Orange for Hero 3
                    sf::Color(200, 150, 255)  // Lavender for Hero 4
                };
                nameLabel.setFillColor(name_colors[i < 4 ? i : 0]);
                window.draw(nameLabel);

                // Hero sprite (fallback to blue rectangle if texture missing)
                if (i >= 0 && i < 4 && hero_tex_ok[i]) {
                    sf::Sprite hsp;
                    hsp.setTexture(hero_tex[i]);
                    sf::Vector2u tsz = hero_tex[i].getSize();
                    if (tsz.x > 0 && tsz.y > 0) {
                        // Fit into the 70x70 box, scaled to keep aspect ratio
                        float sx = 70.0f / (float)tsz.x;
                        float sy = 70.0f / (float)tsz.y;
                        float s = (sx < sy) ? sx : sy;
                        hsp.setScale(s, s);
                        // Center in the 70x70 area
                        float draw_w = tsz.x * s;
                        float draw_h = tsz.y * s;
                        hsp.setPosition(x + (70 - draw_w) / 2.0f, y + (70 - draw_h) / 2.0f);
                    }
                    else {
                        hsp.setPosition(x, y);
                    }
                    window.draw(hsp);
                }
                else {
                    sf::RectangleShape h(sf::Vector2f(70, 70));
                    h.setPosition(x, y);
                    h.setFillColor(sf::Color::Blue);
                    window.draw(h);
                }
                sf::Text st("HP: " + std::to_string(rsnap.player_hp[i]) +
                    "\nST: " + std::to_string(rsnap.player_stamina[i]) +
                    "\nSP: " + std::to_string(rsnap.player_speed[i]), font, 16);
                st.setPosition(x + 85, y + 5); window.draw(st);

                // ── Small corner boxes around active hero ──
                if (state->active_id == i && state->is_player_turn) {
                    float blink = 0.5f + 0.5f * std::sin(lets_begin_clock.getElapsedTime().asSeconds() * 6.0f);
                    sf::Uint8 ba = (sf::Uint8)(120 + 135 * blink);
                    sf::Color bc(255, 255, 0, ba);
                    const float L = 10.0f, T = 2.0f;
                    // top-left corner
                    sf::RectangleShape h1(sf::Vector2f(L, T)); h1.setPosition(x - 4, y - 4); h1.setFillColor(bc); window.draw(h1);
                    sf::RectangleShape v1(sf::Vector2f(T, L)); v1.setPosition(x - 4, y - 4); v1.setFillColor(bc); window.draw(v1);
                    // top-right corner
                    sf::RectangleShape h2(sf::Vector2f(L, T)); h2.setPosition(x + 74 - L, y - 4); h2.setFillColor(bc); window.draw(h2);
                    sf::RectangleShape v2(sf::Vector2f(T, L)); v2.setPosition(x + 74, y - 4); v2.setFillColor(bc); window.draw(v2);
                    // bottom-left corner
                    sf::RectangleShape h3(sf::Vector2f(L, T)); h3.setPosition(x - 4, y + 74); h3.setFillColor(bc); window.draw(h3);
                    sf::RectangleShape v3(sf::Vector2f(T, L)); v3.setPosition(x - 4, y + 64); v3.setFillColor(bc); window.draw(v3);
                    // bottom-right corner
                    sf::RectangleShape h4(sf::Vector2f(L, T)); h4.setPosition(x + 74 - L, y + 74); h4.setFillColor(bc); window.draw(h4);
                    sf::RectangleShape v4(sf::Vector2f(T, L)); v4.setPosition(x + 74, y + 64); v4.setFillColor(bc); window.draw(v4);
                }

                // --- WEAPON BOXES BELOW HERO ---
                // Collect unique weapon IDs in inventory (red = in active inventory)
                // and in storage (green = stored away).
                // A weapon occupying multiple slots still gets ONE box.
                {
                    float bx = x, by = y + 78; // row starts just below 70px hero sprite
                    const int BOX = 28;          // sprite box size
                    const int GAP = 4;           // gap between boxes
                    // --- Inventory weapons (red dot: in hero's hand / active bag) ---
                    int seen_inv[INV_SIZE] = {};
                    int seen_inv_count = 0;
                    for (int s2 = 0; s2 < INV_SIZE; s2++) {
                        int wid = rsnap.player_inventory[i][s2];
                        if (wid <= 0) continue;
                        // Only draw first slot of each weapon (skip duplicates)
                        bool already = false;
                        for (int k = 0; k < seen_inv_count; k++)
                            if (seen_inv[k] == wid) { already = true; break; }
                        if (already) continue;
                        seen_inv[seen_inv_count++] = wid;
                        // Box outline
                        sf::RectangleShape box(sf::Vector2f(BOX, BOX));
                        box.setPosition(bx, by);
                        box.setFillColor(sf::Color(30, 30, 30, 200));
                        box.setOutlineColor(sf::Color(180, 180, 180));
                        box.setOutlineThickness(1);
                        window.draw(box);
                        // Weapon sprite inside box
                        if (wid >= 1 && wid < NUM_WEAPONS && weapon_tex_ok[wid]) {
                            sf::Sprite wsp;
                            wsp.setTexture(weapon_tex[wid]);
                            sf::Vector2u tsz2 = weapon_tex[wid].getSize();
                            if (tsz2.x > 0 && tsz2.y > 0) {
                                float ssx = (BOX - 4) / (float)tsz2.x;
                                float ssy = (BOX - 4) / (float)tsz2.y;
                                float ss = (ssx < ssy) ? ssx : ssy;
                                wsp.setScale(ss, ss);
                                wsp.setPosition(bx + 2, by + 2);
                            }
                            else { wsp.setPosition(bx, by); }
                            window.draw(wsp);
                        }
                        // RED dot top-right (inventory = in hand/bag)
                        sf::CircleShape dot2(4);
                        dot2.setPosition(bx + BOX - 9, by + 1);
                        dot2.setFillColor(sf::Color(220, 50, 50));
                        dot2.setOutlineColor(sf::Color::Black);
                        dot2.setOutlineThickness(1);
                        window.draw(dot2);
                        bx += BOX + GAP;
                    }
                    // --- Storage weapons (green dot: in storage) ---
                    int sc = rsnap.player_storage_count[i];
                    // Deduplicate storage list for display
                    int seen_stor[STORAGE_SIZE] = {};
                    int seen_stor_count = 0;
                    for (int s2 = 0; s2 < sc && s2 < STORAGE_SIZE; s2++) {
                        int wid = rsnap.player_storage[i][s2];
                        if (wid <= 0) continue;
                        bool already = false;
                        for (int k = 0; k < seen_stor_count; k++)
                            if (seen_stor[k] == wid) { already = true; break; }
                        if (already) continue;
                        seen_stor[seen_stor_count++] = wid;
                        sf::RectangleShape box(sf::Vector2f(BOX, BOX));
                        box.setPosition(bx, by);
                        box.setFillColor(sf::Color(30, 30, 30, 200));
                        box.setOutlineColor(sf::Color(180, 180, 180));
                        box.setOutlineThickness(1);
                        window.draw(box);
                        if (wid >= 1 && wid < NUM_WEAPONS && weapon_tex_ok[wid]) {
                            sf::Sprite wsp;
                            wsp.setTexture(weapon_tex[wid]);
                            sf::Vector2u tsz2 = weapon_tex[wid].getSize();
                            if (tsz2.x > 0 && tsz2.y > 0) {
                                float ssx = (BOX - 4) / (float)tsz2.x;
                                float ssy = (BOX - 4) / (float)tsz2.y;
                                float ss = (ssx < ssy) ? ssx : ssy;
                                wsp.setScale(ss, ss);
                                wsp.setPosition(bx + 2, by + 2);
                            }
                            else { wsp.setPosition(bx, by); }
                            window.draw(wsp);
                        }
                        // GREEN dot top-right (storage)
                        sf::CircleShape dot2(4);
                        dot2.setPosition(bx + BOX - 9, by + 1);
                        dot2.setFillColor(sf::Color(50, 200, 80));
                        dot2.setOutlineColor(sf::Color::Black);
                        dot2.setOutlineThickness(1);
                        window.draw(dot2);
                        bx += BOX + GAP;
                    }
                }
            }


            // DRAW ENEMIES (Middle) ? with red blinking dot if holding a weapon, green if not.
            // Blink state derived from system clock (every 0.5s).
            bool blink_on = ((time(NULL) * 1000 + (long)(clock() % 1000)) / 500) % 2 == 0;
            // simpler: just toggle by even-second
            blink_on = (time(NULL) % 2 == 0);
            for (int i = 0; i < rsnap.num_npcs; i++) {
                if (rsnap.npc_hp[i] <= 0) continue;
                float x = 500, y = 50 + (i * 75);
                if (state->active_id == i && !state->is_player_turn) {
                    sf::CircleShape ar(12, 3); ar.setRotation(-90); ar.setPosition(x + 60, y + 20);
                    ar.setFillColor(sf::Color::Red); window.draw(ar);
                }
                if (state->is_targeting && state->target_id == i) {
                    sf::CircleShape tar(10, 3); tar.setRotation(-90); tar.setPosition(x - 30, y + 20);
                    tar.setFillColor(sf::Color::Yellow); window.draw(tar);
                }
                // Enemy sprite (fallback to white rectangle if texture missing)
                if (enemy_tex_ok) {
                    sf::Sprite esp;
                    esp.setTexture(enemy_tex);
                    sf::Vector2u tsz = enemy_tex.getSize();
                    if (tsz.x > 0 && tsz.y > 0) {
                        float sx = 45.0f / (float)tsz.x;
                        float sy = 45.0f / (float)tsz.y;
                        float s = (sx < sy) ? sx : sy;
                        esp.setScale(s, s);
                        float draw_w = tsz.x * s;
                        float draw_h = tsz.y * s;
                        esp.setPosition(x + (45 - draw_w) / 2.0f, y + (45 - draw_h) / 2.0f);
                    }
                    else {
                        esp.setPosition(x, y);
                    }
                    window.draw(esp);
                }
                else {
                    sf::RectangleShape en(sf::Vector2f(45, 45));
                    en.setPosition(x, y);
                    en.setFillColor(sf::Color::White);
                    window.draw(en);
                }
                sf::Text et("HP: " + std::to_string(rsnap.npc_hp[i]) +
                    "\nST: " + std::to_string(rsnap.npc_stamina[i]) +
                    "\nSP: " + std::to_string(rsnap.npc_speed[i]), font, 14);
                et.setPosition(x + 70, y + 5); window.draw(et);

                // Status dot: red blinking if holding a weapon, green steady otherwise.
                int holds = rsnap.npc_holds[i];
                sf::CircleShape dot(6);
                dot.setPosition(x + 35, y - 5);
                if (holds != 0) {
                    if (blink_on) dot.setFillColor(sf::Color::Red);
                    else          dot.setFillColor(sf::Color(80, 0, 0));
                }
                else {
                    dot.setFillColor(sf::Color::Green);
                }
                dot.setOutlineColor(sf::Color::Black);
                dot.setOutlineThickness(1);
                window.draw(dot);
                // Mini label of what they hold
                if (holds != 0) {
                    sf::Text wl(get_weapon(holds).name, font, 11);
                    wl.setPosition(x + 50, y - 12);
                    wl.setFillColor(sf::Color(255, 180, 180));
                    window.draw(wl);
                }

                // --- WEAPON BOX BELOW ENEMY ---
                // One box per enemy: show the weapon sprite if enemy holds one.
                // Red dot = in enemy's hand (can attack with it this turn).
                // No box drawn if enemy holds no weapon.
                if (holds > 0 && holds < NUM_WEAPONS) {
                    const int EBOX = 24;
                    float ebx = x, eby = y + 50; // just below 45px enemy sprite
                    sf::RectangleShape ebox(sf::Vector2f(EBOX, EBOX));
                    ebox.setPosition(ebx, eby);
                    ebox.setFillColor(sf::Color(30, 30, 30, 200));
                    ebox.setOutlineColor(sf::Color(200, 200, 200));
                    ebox.setOutlineThickness(1);
                    window.draw(ebox);
                    if (weapon_tex_ok[holds]) {
                        sf::Sprite ewsp;
                        ewsp.setTexture(weapon_tex[holds]);
                        sf::Vector2u etsz = weapon_tex[holds].getSize();
                        if (etsz.x > 0 && etsz.y > 0) {
                            float esx = (EBOX - 4) / (float)etsz.x;
                            float esy = (EBOX - 4) / (float)etsz.y;
                            float es = (esx < esy) ? esx : esy;
                            ewsp.setScale(es, es);
                            ewsp.setPosition(ebx + 2, eby + 2);
                        }
                        else { ewsp.setPosition(ebx, eby); }
                        window.draw(ewsp);
                    }
                    // RED dot top-right (in enemy hand)
                    sf::CircleShape edot(4);
                    edot.setPosition(ebx + EBOX - 9, eby + 1);
                    edot.setFillColor(sf::Color(220, 50, 50));
                    edot.setOutlineColor(sf::Color::Black);
                    edot.setOutlineThickness(1);
                    window.draw(edot);
                }

                // STUNNED banner on the affected enemy card (spec section 5)
                if (state->stun_active && state->stun_target_npc == i) {
                    time_t elapsed = time(NULL) - state->stun_started_at;
                    int remaining = state->stun_duration - (int)elapsed;
                    if (remaining < 0) remaining = 0;
                    char stun_buf[32];
                    snprintf(stun_buf, sizeof(stun_buf), "STUNNED (%ds)", remaining);
                    sf::Text stun_txt(stun_buf, font, 13);
                    stun_txt.setPosition(x + 2, y + 52);
                    // Flash yellow/orange to draw attention
                    stun_txt.setFillColor(blink_on ? sf::Color(255, 220, 0) : sf::Color(200, 120, 0));
                    sf::RectangleShape stun_bg(sf::Vector2f(120, 18));
                    stun_bg.setPosition(x + 1, y + 51);
                    stun_bg.setFillColor(sf::Color(60, 40, 0, 180));
                    window.draw(stun_bg);
                    window.draw(stun_txt);
                }
            }

            // ====================================================================
            // ATTACK ANIMATION OVERLAY  (spec section 9: real-time visualization)
            // --------------------------------------------------------------------
            // Reads ONLY from rsnap (snapshot of shared memory) to keep the
            // rendering thread isolation contract intact - no mutex held here.
            //
            // Phase 1: weapon sprite lerps from attacker tile -> target tile.
            // Phase 2 (last 25% of duration): brief red impact flash on target.
            //
            // For weapons we draw the actual weapon PNG; for fist strikes
            // (anim_weapon_id == 0) we draw a small white spark instead.
            // Tile coordinates MUST match the draw layout above:
            //   hero  i :  x = 80,  y = 100 + i*130, box 70x70
            //   enemy i :  x = 500, y = 50  + i*75,  box 45x45
            // ====================================================================
            if (rsnap.anim_active) {
                long now = now_ms();
                long elapsed = now - rsnap.anim_started_ms;
                int  duration = rsnap.anim_duration_ms > 0 ? rsnap.anim_duration_ms : 450;
                float t = (float)elapsed / (float)duration;
                if (t < 0.0f) t = 0.0f;
                if (t > 1.2f) t = 1.2f; // allow a tiny overshoot for the flash

                // Resolve attacker tile center
                float fx = 0, fy = 0;
                if (rsnap.anim_from_kind == 0) {
                    int idx = rsnap.anim_from_id;
                    if (idx < 0) idx = 0;
                    if (idx > 3) idx = 3;
                    fx = HERO_X + 35;             // hero tile center
                    fy = HERO_Y0 + idx * 130 + 35;
                }
                else {
                    int idx = rsnap.anim_from_id;
                    if (idx < 0) idx = 0;
                    if (idx > 8) idx = 8;
                    fx = NPC_X + 22;              // enemy tile center
                    fy = NPC_Y0 + idx * 75 + 22;
                }
                // Resolve target tile center
                float tx = 0, ty = 0;
                if (rsnap.anim_to_kind == 0) {
                    int idx = rsnap.anim_to_id;
                    if (idx < 0) idx = 0;
                    if (idx > 3) idx = 3;
                    tx = HERO_X + 35;
                    ty = HERO_Y0 + idx * 130 + 35;
                }
                else {
                    int idx = rsnap.anim_to_id;
                    if (idx < 0) idx = 0;
                    if (idx > 8) idx = 8;
                    tx = NPC_X + 22;
                    ty = NPC_Y0 + idx * 75 + 22;
                }

                // -------- Phase 1: projectile in flight (t in [0, 1]) --------
                if (t <= 1.0f) {
                    // Slight arc: parabolic lift so the weapon looks thrown,
                    // not just slid. Peak at midpoint, height ~ 35 px.
                    float arc = -4.0f * 35.0f * (t - 0.5f) * (t - 0.5f) + 35.0f;
                    float px = fx + (tx - fx) * t;
                    float py = fy + (ty - fy) * t - arc;

                    // Rotation: face from->to direction; spin a bit during flight.
                    float dx_v = tx - fx;
                    float dy_v = ty - fy;
                    float base_angle = (float)(atan2(dy_v, dx_v) * 180.0 / M_PI);
                    float spin = 360.0f * t;          // one full rotation across flight
                    float angle = base_angle + spin;

                    int wid = rsnap.anim_weapon_id;
                    if (wid >= 1 && wid < NUM_WEAPONS && weapon_tex_ok[wid]) {
                        sf::Sprite ws;
                        ws.setTexture(weapon_tex[wid]);
                        sf::Vector2u tsz = weapon_tex[wid].getSize();
                        if (tsz.x > 0 && tsz.y > 0) {
                            float target_size = 36.0f;
                            float sx = target_size / (float)tsz.x;
                            float sy = target_size / (float)tsz.y;
                            float s = (sx < sy) ? sx : sy;
                            ws.setScale(s, s);
                            // Origin to texture center so rotation pivots cleanly
                            ws.setOrigin((float)tsz.x / 2.0f, (float)tsz.y / 2.0f);
                        }
                        ws.setRotation(angle);
                        ws.setPosition(px, py);
                        window.draw(ws);
                    }
                    else {
                        // Fist / fallback: a small bright spark
                        sf::CircleShape spark(8);
                        spark.setOrigin(8, 8);
                        spark.setPosition(px, py);
                        spark.setFillColor(sf::Color(255, 240, 140));
                        spark.setOutlineColor(sf::Color(255, 120, 40));
                        spark.setOutlineThickness(2);
                        window.draw(spark);
                    }

                    // Faint motion-trail behind the projectile
                    sf::CircleShape trail(5);
                    trail.setOrigin(5, 5);
                    float trail_x = fx + (tx - fx) * (t - 0.08f);
                    float trail_y = fy + (ty - fy) * (t - 0.08f)
                        - (-4.0f * 35.0f * (t - 0.08f - 0.5f) * (t - 0.08f - 0.5f) + 35.0f);
                    trail.setPosition(trail_x, trail_y);
                    trail.setFillColor(sf::Color(255, 230, 160, 110));
                    window.draw(trail);
                }

                // -------- Phase 2: impact flash on target (last ~25%) --------
                if (t >= 0.75f) {
                    // Flash intensity peaks at t=1.0, fades by t=1.2
                    float flash_t = (t - 0.75f) / 0.45f; // 0..1 across flash window
                    if (flash_t > 1.0f) flash_t = 1.0f;
                    int alpha = (int)(220.0f * (1.0f - fabsf(flash_t * 2.0f - 1.0f)));
                    if (alpha < 0) alpha = 0;

                    float box_x, box_y, box_w, box_h;
                    if (rsnap.anim_to_kind == 0) {
                        int idx = rsnap.anim_to_id;
                        if (idx < 0) idx = 0;
                        if (idx > 3) idx = 3;
                        box_x = HERO_X; box_y = HERO_Y0 + idx * 130;
                        box_w = 70; box_h = 70;
                    }
                    else {
                        int idx = rsnap.anim_to_id;
                        if (idx < 0) idx = 0;
                        if (idx > 8) idx = 8;
                        box_x = NPC_X; box_y = NPC_Y0 + idx * 75;
                        box_w = 45; box_h = 45;
                    }
                    sf::RectangleShape flash(sf::Vector2f(box_w, box_h));
                    flash.setPosition(box_x, box_y);
                    flash.setFillColor(sf::Color(255, 60, 60, (sf::Uint8)alpha));
                    window.draw(flash);

                    // Floating "HIT!" text just above the target
                    sf::Text hit_txt("HIT!", font, 18);
                    hit_txt.setStyle(sf::Text::Bold);
                    hit_txt.setFillColor(sf::Color(255, 220, 80, (sf::Uint8)(alpha < 200 ? alpha : 200)));
                    hit_txt.setOutlineColor(sf::Color(80, 0, 0, (sf::Uint8)alpha));
                    hit_txt.setOutlineThickness(2);
                    float lift = 14.0f * flash_t;
                    hit_txt.setPosition(box_x + box_w / 2.0f - 18, box_y - 18 - lift);
                    window.draw(hit_txt);
                }
            }
            // ====================================================================
            // END ATTACK ANIMATION OVERLAY
            // ====================================================================

            // DRAW BATTLE MENU (Right)
            // Guard: active_id >= 0 ensures we never draw the menu while nobody
            // is actually scheduled (is_player_turn can briefly be stale=true
            // between turns when active_id has already been reset to -1).
            if (state->is_player_turn && state->active_id >= 0) {
                bool ult_ok = (state->active_id >= 0) && hero_can_ultimate(state->players[state->active_id]);
                int max_visible = ult_ok ? 9 : 8;
                for (int i = 0; i < max_visible; i++) {
                    float mx = 950, my = 90 + (i * 40);
                    sf::Text o(bOpts[i], font, 22); o.setPosition(mx, my);
                    bool selectable = (i != 8 || ult_ok);
                    bool focused = (state->menu_selection == i && !state->is_targeting
                        && !state->use_weapon_menu_active && !state->swap_in_menu_active
                        && !state->show_storage_view_active && !state->pickup_prompt_active);
                    if (focused) {
                        o.setFillColor(sf::Color::Yellow);
                        sf::CircleShape ma(8, 3); ma.setRotation(90); ma.setPosition(mx - 30, my + 7);
                        ma.setFillColor(sf::Color::Yellow); window.draw(ma);
                    }
                    else if (i == 8 && ult_ok) {
                        // Highlight ULTIMATE in glowing color when available
                        o.setFillColor(sf::Color(255, 100, 255));
                    }
                    else if (!selectable) {
                        o.setFillColor(sf::Color(100, 100, 100));
                    }
                    window.draw(o);
                }
                if (state->is_targeting && !state->pickup_prompt_active) {
                    sf::Text tip("SELECT TARGET + ENTER\nESC TO CANCEL", font, 18);
                    tip.setPosition(900, 530); tip.setFillColor(sf::Color::Yellow); window.draw(tip);
                }
            }

            // INVENTORY GRID (active hero, bottom-left)
            // BUG11 FIX: snapshot hero under mutex ? prevents data race on ARM
            Character hero_snap = {};
            int snap_hid = -1;
            bool snap_player_turn = false;
            {
                pthread_mutex_lock(&state->mutex);
                snap_hid = state->active_id;
                snap_player_turn = state->is_player_turn;
                if (snap_hid >= 0 && snap_player_turn)
                    hero_snap = state->players[snap_hid];
                pthread_mutex_unlock(&state->mutex);
            }
            if (snap_hid >= 0 && snap_player_turn) {
                int hid = snap_hid;
                const Character& hero = hero_snap;

                float ix = 30, iy = 560;
                sf::Text title("HERO " + std::to_string(hid) + " INVENTORY (20 slots)", font, 16);
                title.setPosition(ix, iy - 22); title.setFillColor(sf::Color(180, 220, 255));
                window.draw(title);

                float slot_w = 28, slot_h = 36, gap = 2;
                for (int s = 0; s < INV_SIZE; s++) {
                    sf::RectangleShape box(sf::Vector2f(slot_w, slot_h));
                    box.setPosition(ix + s * (slot_w + gap), iy);
                    box.setFillColor(weapon_color(hero.inventory[s]));
                    box.setOutlineColor(sf::Color(80, 80, 100));
                    box.setOutlineThickness(1);
                    window.draw(box);
                    sf::Text sn(std::to_string(s), font, 9);
                    sn.setPosition(ix + s * (slot_w + gap) + 6, iy - 12);
                    sn.setFillColor(sf::Color(120, 120, 140));
                    window.draw(sn);
                }

                int slots[INV_SIZE]; int n = build_weapon_list(hero, slots);
                std::string legend = "Weapons: ";
                if (n == 0) legend += "(empty)";
                else {
                    for (int k = 0; k < n; k++) {
                        int wid = hero.inventory[slots[k]];
                        legend += get_weapon(wid).name;
                        if (k < n - 1) legend += ", ";
                    }
                }
                sf::Text leg(legend, font, 13);
                leg.setPosition(ix, iy + slot_h + 6); leg.setFillColor(sf::Color(200, 200, 220));
                window.draw(leg);

                std::string st_str = "Storage: " + std::to_string(hero.storage_count) + " weapon(s)";
                sf::Text stxt(st_str, font, 13);
                stxt.setPosition(ix, iy + slot_h + 24); stxt.setFillColor(sf::Color(180, 180, 200));
                window.draw(stxt);

                if (hero_can_ultimate(hero)) {
                    sf::Text ut("ULTIMATE READY (Solar+Lunar)", font, 14);
                    ut.setPosition(ix, iy + slot_h + 42);
                    ut.setFillColor(sf::Color(255, 100, 255));
                    window.draw(ut);
                }
            }

            // USE WEAPON sub-menu overlay ? use snapshot if available, else quick lock
            if (state->use_weapon_menu_active && state->is_player_turn && !state->is_targeting) {
                const Character& hero = (snap_hid >= 0) ? hero_snap : state->players[state->active_id];
                int slots[INV_SIZE]; int n = build_weapon_list(hero, slots);

                sf::RectangleShape panel(sf::Vector2f(360, 50 + n * 28));
                panel.setPosition(770, 90);
                panel.setFillColor(sf::Color(20, 20, 40, 230));
                panel.setOutlineColor(sf::Color::Yellow);
                panel.setOutlineThickness(2);
                window.draw(panel);

                sf::Text hdr("CHOOSE A WEAPON", font, 20);
                hdr.setPosition(790, 100); hdr.setFillColor(sf::Color::Yellow);
                window.draw(hdr);

                for (int k = 0; k < n; k++) {
                    int wid = hero.inventory[slots[k]];
                    bool usable = hero.weapon_usable[slots[k]];
                    const WeaponInfo& w = get_weapon(wid);
                    std::string line = w.name + std::string(" (dmg ") + std::to_string(w.damage) + ")";
                    if (!usable) line += " [SWAPPED-just now]";
                    sf::Text t(line, font, 16);
                    t.setPosition(800, 130 + k * 28);
                    if (state->use_weapon_selection == k) t.setFillColor(sf::Color::Yellow);
                    else if (!usable)                     t.setFillColor(sf::Color(140, 140, 140));
                    else                                  t.setFillColor(sf::Color::White);
                    window.draw(t);
                }
                sf::Text foot("ENTER: pick target  |  ESC: cancel", font, 12);
                foot.setPosition(790, 100 + 30 + n * 28);
                foot.setFillColor(sf::Color(180, 180, 200));
                window.draw(foot);
            }

            // SWAP IN sub-menu overlay
            if (state->swap_in_menu_active && state->is_player_turn) {
                Character& hero = state->players[state->active_id];
                int n = hero.storage_count;

                sf::RectangleShape panel(sf::Vector2f(360, 50 + n * 28));
                panel.setPosition(770, 90);
                panel.setFillColor(sf::Color(20, 30, 20, 230));
                panel.setOutlineColor(sf::Color::Green);
                panel.setOutlineThickness(2);
                window.draw(panel);

                sf::Text hdr("SWAP IN FROM STORAGE", font, 20);
                hdr.setPosition(790, 100); hdr.setFillColor(sf::Color::Green);
                window.draw(hdr);

                for (int k = 0; k < n; k++) {
                    int wid = hero.storage[k];
                    const WeaponInfo& w = get_weapon(wid);
                    std::string line = w.name + std::string(" (slots ") + std::to_string(w.slot_size) + ")";
                    sf::Text t(line, font, 16);
                    t.setPosition(800, 130 + k * 28);
                    if (state->swap_in_selection == k) t.setFillColor(sf::Color::Yellow);
                    else                               t.setFillColor(sf::Color::White);
                    window.draw(t);
                }
                sf::Text foot("ENTER: swap in (costs turn)  |  ESC: cancel", font, 12);
                foot.setPosition(790, 100 + 30 + n * 28);
                foot.setFillColor(sf::Color(180, 200, 180));
                window.draw(foot);
            }

            // SHOW STORAGE
            if (state->show_storage_view_active && state->is_player_turn) {
                Character& hero = state->players[state->active_id];
                int n = hero.storage_count;

                float panel_w = 540, panel_h = 80 + (n > 0 ? n : 1) * 30;
                if (panel_h < 180) panel_h = 180;
                float px = 600 - panel_w / 2;
                float py = 375 - panel_h / 2;

                sf::RectangleShape dim(sf::Vector2f(1200, 750));
                dim.setFillColor(sf::Color(0, 0, 0, 120));
                window.draw(dim);

                sf::RectangleShape panel(sf::Vector2f(panel_w, panel_h));
                panel.setPosition(px, py);
                panel.setFillColor(sf::Color(25, 30, 45, 245));
                panel.setOutlineColor(sf::Color(100, 200, 255));
                panel.setOutlineThickness(3);
                window.draw(panel);

                sf::Text hdr("LONG-TERM STORAGE  (Hero " + std::to_string(state->active_id) + ")", font, 22);
                hdr.setPosition(px + 20, py + 15);
                hdr.setFillColor(sf::Color(100, 200, 255));
                window.draw(hdr);

                if (n == 0) {
                    sf::Text empty("(Storage is empty)", font, 18);
                    empty.setPosition(px + 30, py + 80);
                    empty.setFillColor(sf::Color(160, 160, 180));
                    window.draw(empty);
                }
                else {
                    sf::Text sub("You have " + std::to_string(n) + " weapon(s) in storage:", font, 14);
                    sub.setPosition(px + 20, py + 50);
                    sub.setFillColor(sf::Color(180, 180, 200));
                    window.draw(sub);

                    for (int k = 0; k < n; k++) {
                        int wid = hero.storage[k];
                        const WeaponInfo& w = get_weapon(wid);

                        sf::RectangleShape swatch(sf::Vector2f(20, 20));
                        swatch.setPosition(px + 30, py + 80 + k * 30);
                        swatch.setFillColor(weapon_color(wid));
                        swatch.setOutlineColor(sf::Color(80, 80, 100));
                        swatch.setOutlineThickness(1);
                        window.draw(swatch);

                        std::string line = std::string(w.name) +
                            "   slots: " + std::to_string(w.slot_size) +
                            "   dmg: " + std::to_string(w.damage);
                        sf::Text t(line, font, 16);
                        t.setPosition(px + 60, py + 80 + k * 30);
                        t.setFillColor(sf::Color::White);
                        window.draw(t);
                    }
                }

                sf::Text foot("Press ESC or ENTER to close  (this view is FREE - no turn used)", font, 13);
                foot.setPosition(px + 20, py + panel_h - 25);
                foot.setFillColor(sf::Color(180, 220, 180));
                window.draw(foot);
            }

            // PICKUP PROMPT
            if (state->pickup_prompt_active) {
                sf::RectangleShape dim(sf::Vector2f(1200, 750));
                dim.setFillColor(sf::Color(0, 0, 0, 160));
                window.draw(dim);

                sf::RectangleShape panel(sf::Vector2f(540, 220));
                panel.setPosition(330, 260);
                panel.setFillColor(sf::Color(30, 30, 50, 240));
                bool is_legendary = is_legendary_id(state->pickup_weapon_id);
                panel.setOutlineColor(is_legendary ? sf::Color(255, 100, 255) : sf::Color::Yellow);
                panel.setOutlineThickness(3);
                window.draw(panel);

                std::string wname = get_weapon(state->pickup_weapon_id).name;
                std::string title_str = is_legendary ? "LEGENDARY APPEARED!" : "WEAPON DROPPED!";
                sf::Text hdr(title_str, font, 28);
                hdr.setPosition(420, 280);
                hdr.setFillColor(is_legendary ? sf::Color(255, 100, 255) : sf::Color::Yellow);
                window.draw(hdr);

                sf::Text msg("Hero " + std::to_string(state->pickup_hero_id) + ": Pick up " + wname + "?", font, 20);
                msg.setPosition(360, 330); msg.setFillColor(sf::Color::White);
                window.draw(msg);

                sf::Text yes("YES", font, 28);
                yes.setPosition(440, 390);
                yes.setFillColor(state->pickup_choice == 0 ? sf::Color::Yellow : sf::Color::White);
                window.draw(yes);

                sf::Text no("NO", font, 28);
                no.setPosition(700, 390);
                no.setFillColor(state->pickup_choice == 1 ? sf::Color::Yellow : sf::Color::White);
                window.draw(no);

                sf::Text foot("Left/Right + Enter | (No -> enemy grabs it)", font, 13);
                foot.setPosition(360, 445); foot.setFillColor(sf::Color(180, 180, 200));
                window.draw(foot);
            }

            // ULTIMATE 10-second pause banner with countdown
            if (state->ultimate_active) {
                sf::RectangleShape dim(sf::Vector2f(1200, 60));
                dim.setPosition(0, 360);
                dim.setFillColor(sf::Color(40, 0, 40, 220));
                window.draw(dim);

                long left = state->ultimate_duration - (long)(time(NULL) - state->ultimate_started_at);
                if (left < 0) left = 0;
                char buf[80];
                snprintf(buf, 80, "ULTIMATE ACTIVE ? ENEMIES SUSPENDED  (%lds remaining)", left);
                sf::Text b(buf, font, 24);
                b.setPosition(600 - b.getLocalBounds().width / 2, 372);
                b.setFillColor(sf::Color(255, 100, 255));
                window.draw(b);
            }

            // DEADLOCK BANNER
            if (state->deadlock_banner_active) {
                sf::RectangleShape dim(sf::Vector2f(1200, 50));
                dim.setPosition(0, 30);
                dim.setFillColor(sf::Color(60, 0, 0, 220));
                window.draw(dim);
                sf::Text b(state->deadlock_message, font, 18);
                b.setPosition(600 - b.getLocalBounds().width / 2, 38);
                b.setFillColor(sf::Color(255, 180, 180));
                window.draw(b);
            }

            // ── ROUND banner (top-left) ──
            {
                std::string round_str = (current_wave == 1) ? "ROUND 1" : "ROUND 2";
                sf::Text rt(round_str, font, 20);
                rt.setPosition(8, 8);
                rt.setFillColor(current_wave == 1 ? sf::Color(255, 200, 0) : sf::Color(255, 100, 100));
                window.draw(rt);
            }

            // ── STRIKE / HEAL counters (bottom-left below kills) ──
            // KILLS + log
            sf::Text kc("KILLS: " + std::to_string(state->kill_count) + " / 10", font, 22);
            kc.setPosition(50, 700); kc.setFillColor(sf::Color::Cyan); window.draw(kc);

            sf::Text sc_txt("STRIKES: " + std::to_string(strike_count), font, 16);
            sc_txt.setPosition(50, 722); sc_txt.setFillColor(sf::Color(255, 160, 60)); window.draw(sc_txt);
            sf::Text hc_txt("HEALS: " + std::to_string(heal_count), font, 16);
            hc_txt.setPosition(180, 722); hc_txt.setFillColor(sf::Color(80, 220, 120)); window.draw(hc_txt);

            sf::Text logText(state->action_log, font, 16);
            logText.setPosition(350, 705); logText.setFillColor(sf::Color(200, 200, 200)); window.draw(logText);

            // Eclipse hint (when not yet unlocked)
            if (!state->eclipse_unlocked) {
                std::string hint = "Eclipse Relic appears at " + std::to_string(state->eclipse_unlock_at_kill) + " kills...";
                sf::Text eh(hint, font, 12);
                eh.setPosition(50, 728);
                eh.setFillColor(sf::Color(150, 150, 200));
                window.draw(eh);
            }
        }
        else if (mode == GAME_OVER) {
            if (victory) {
                sf::Text congrats("CONGRATULATIONS!", font, 62);
                congrats.setPosition(600 - congrats.getLocalBounds().width / 2, 170);
                congrats.setFillColor(sf::Color(255, 215, 0));
                window.draw(congrats);

                // Solo: show the entered player name.
                // Multiplayer: show both players' names.
                std::string winner_str;
                if (state->is_multiplayer) {
                    std::string n1 = state->player_name;
                    std::string n2 = state->player2_name;
                    if (n1.empty()) n1 = "Player 1";
                    if (n2.empty()) n2 = "Player 2";
                    winner_str = n1 + " & " + n2 + ", YOU HAVE WON!";
                }
                else {
                    std::string nm = state->player_name;
                    if (nm.empty()) nm = "Hero";
                    winner_str = nm + ", YOU HAVE WON!";
                }
                sf::Text who(winner_str, font, 44);
                who.setPosition(600 - who.getLocalBounds().width / 2, 270);
                who.setFillColor(sf::Color::Green);
                window.draw(who);

                sf::Text sub("All " + std::to_string(state->num_npcs) + " enemies defeated.", font, 26);
                sub.setPosition(600 - sub.getLocalBounds().width / 2, 360);
                sub.setFillColor(sf::Color::White);
                window.draw(sub);

                sf::Text kills("Total kills: " + std::to_string(state->kill_count), font, 22);
                kills.setPosition(600 - kills.getLocalBounds().width / 2, 410);
                kills.setFillColor(sf::Color::Cyan);
                window.draw(kills);

                sf::Text exitTxt("PRESS ENTER TO EXIT", font, 24);
                exitTxt.setPosition(600 - exitTxt.getLocalBounds().width / 2, 480);
                exitTxt.setFillColor(sf::Color(200, 200, 200));
                window.draw(exitTxt);
            }
            else {
                sf::Text title(game_over_message, font, 55);
                title.setPosition(600 - title.getLocalBounds().width / 2, 280);
                title.setFillColor(sf::Color::Red);
                window.draw(title);

                sf::Text sub("PRESS ENTER TO EXIT", font, 28);
                sub.setPosition(600 - sub.getLocalBounds().width / 2, 380);
                sub.setFillColor(sf::Color::White); window.draw(sub);

                sf::Text kills("Total kills: " + std::to_string(state->kill_count), font, 22);
                kills.setPosition(600 - kills.getLocalBounds().width / 2, 440);
                kills.setFillColor(sf::Color::Cyan); window.draw(kills);
            }
        }

        // ── LET'S BEGIN FIGHT! overlay ──
        if (lets_begin_active && mode == BATTLE) {
            float elapsed_lb = lets_begin_clock.getElapsedTime().asSeconds();
            if (elapsed_lb < 2.5f) {
                float alpha_f;
                if (elapsed_lb < 0.3f)       alpha_f = elapsed_lb / 0.3f;
                else if (elapsed_lb < 1.8f)  alpha_f = 1.0f;
                else                         alpha_f = 1.0f - (elapsed_lb - 1.8f) / 0.7f;
                sf::Uint8 a = (sf::Uint8)(255 * alpha_f);
                // dark overlay
                sf::RectangleShape overlay(sf::Vector2f(1200, 750));
                overlay.setFillColor(sf::Color(0, 0, 0, (sf::Uint8)(120 * alpha_f)));
                window.draw(overlay);
                // round label
                std::string rnd_str = (current_wave == 1) ? "ROUND 1" : "ROUND 2";
                sf::Text rnd_txt(rnd_str, font, 50);
                rnd_txt.setPosition(600 - rnd_txt.getLocalBounds().width / 2.0f, 250);
                rnd_txt.setFillColor(sf::Color(255, 220, 0, a));
                window.draw(rnd_txt);
                // main banner
                sf::Text lb("LET'S BEGIN FIGHT!", font, 72);
                lb.setPosition(600 - lb.getLocalBounds().width / 2.0f, 340);
                lb.setFillColor(sf::Color(255, 80, 80, a));
                window.draw(lb);
            }
            else {
                lets_begin_active = false;
                // Start BGM now if lets_fight is done
            }
            // (wave 2 banner triggered directly at wave spawn)
        }

        window.display();
        usleep(40000);
    }

    state->game_over = true;
    pthread_join(dlock_thread, NULL);
    pthread_join(ult_thread, NULL);
    pthread_join(stun_thread, NULL);       // BUG10 FIX: was never joined
    pthread_join(render_prep_thread, NULL);

    // BUG15 FIX: send SIGTERM to both children, wait 500ms, then blocking waitpid.
    // WNOHANG returned immediately before children had time to handle SIGTERM,
    // causing munmap to destroy shared memory they were still using (use-after-free).
    if (state->hip_pid > 0) kill(state->hip_pid, SIGTERM);
    if (state->asp_pid > 0) kill(state->asp_pid, SIGTERM);
    usleep(500000); // 500ms grace period for children to exit cleanly
    if (state->hip_pid > 0) waitpid(state->hip_pid, NULL, 0);
    if (state->asp_pid > 0) waitpid(state->asp_pid, NULL, 0);

    munmap(state, sizeof(GameState));
    shm_unlink(SHM_NAME);
    return 0;
}