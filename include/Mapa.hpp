#pragma once

#include "Posicao.hpp"
#include <string>
#include <vector>

class Mapa
{
  private:
    std::vector<std::string> grade;

  public:
    Mapa();

    const std::vector<std::string> &getGrade() const;

    bool isTransitavel(const Posicao) const;

    bool hasPastilhas() const;

    bool consumirPastilha(const Posicao);
};
