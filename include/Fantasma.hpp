#pragma once
#include "Mapa.hpp"
#include "Posicao.hpp"

class Fantasma
{
  private:
    Posicao posicao;

  public:
    explicit Fantasma(Posicao = Posicao{19, 5});

    Posicao getPosicao() const;

    int getX() const;
    int getY() const;

    void mover(const Mapa &);
};
