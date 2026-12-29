#include "Mapa.hpp"
#include <algorithm>

Mapa::Mapa()
{
    grade = {"#####################", //
             "#.........#.........#", //
             "#.###.###.#.###.###.#", //
             "#...................#", //
             "#.###.#.#####.#.###.#", //
             "#...................#", //
             "#####################"};
}

const std::vector<std::string> &Mapa::getGrade() const
{
    return grade;
}

bool Mapa::isTransitavel(const Posicao posicao) const
{
    const int x = posicao.getX();
    const int y = posicao.getY();

    if (y < 0 || y >= static_cast<int>(grade.size()))
    {
        return false;
    }

    if (x < 0 || x >= static_cast<int>(grade[y].size()))
    {
        return false;
    }

    return grade[y][x] != '#';
}

bool Mapa::hasPastilhas() const
{
    return std::any_of(                                                        //
        grade.begin(),                                                         //
        grade.end(),                                                           //
        [](const auto &linha) { return linha.find('.') != std::string::npos; } //
    );
}

bool Mapa::consumirPastilha(const Posicao posicao)
{
    if (!isTransitavel(posicao))
    {
        return false;
    }

    if (grade[posicao.getY()][posicao.getX()] == '.')
    {
        grade[posicao.getY()][posicao.getX()] = ' ';
        return true;
    }

    return false;
}
