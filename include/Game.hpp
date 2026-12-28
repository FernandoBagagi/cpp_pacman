#pragma once

#include "Map.hpp"
#include "Player.hpp"
#include "Ghost.hpp"
#include <chrono>

class Game
{
private:
    Map map;
    Player player{1, 1};
    Ghost ghost{19, 5};

    bool running = true;
    bool won = false;

    int score = 1;
    int lives = 3;

    using Clock = std::chrono::steady_clock;

    Clock::time_point startTime;
    Clock::time_point lastGhostUpdate;

    void init();
    void processInput();
    void update();
    void render();
    void finish();

public:
    void run();
};
