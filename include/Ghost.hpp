#pragma once
#include "Map.hpp"
#include "Posicao.hpp"

class Ghost
{
  private:
    Posicao position;

  public:
    explicit Ghost(Posicao = Posicao{19, 5});

    int getX() const;
    int getY() const;

    void update(const Map &);
};
