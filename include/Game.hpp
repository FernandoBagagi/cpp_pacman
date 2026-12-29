#pragma once

#include "Fantasma.hpp"
#include "Jogador.hpp"
#include "Mapa.hpp"
#include <chrono>

class Game
{
  private:
    Mapa mapa;
    Jogador jogador;
    Fantasma fantasma;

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
    void render() const;
    void finish() const;

  public:
    void run();
};
