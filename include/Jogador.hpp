#pragma once
#include "Posicao.hpp"

class Jogador
{
  private:
    Posicao posicao;

  public:
    explicit Jogador(Posicao = Posicao{1, 1});

    Posicao getPosicao() const;

    int getX() const;
    int getY() const;

    void mover(int, int);

    void reset(Posicao = Posicao{1, 1});
};
