#pragma once

#include "Fantasma.hpp"
#include "Jogador.hpp"
#include "Mapa.hpp"
#include <chrono>

class Jogo
{
  private:
    Mapa mapa;
    Jogador jogador;
    Fantasma fantasma;

    bool emExecucao = true;
    bool venceu = false;

    int pontuacao = 1;
    int vidas = 3;

    using Clock = std::chrono::steady_clock;

    Clock::time_point instanteInicial;
    Clock::time_point ultimaMovimentacaoFantasma;

    void inicializar();
    void processarEntrada();
    void atualizarEstado();
    void rederizar() const;
    void finalizar() const;

  public:
    void run();
};
