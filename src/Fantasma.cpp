#include "Fantasma.hpp"
#include <array>
#include <random>

Fantasma::Fantasma(Posicao posicao) : posicao(posicao)
{
}

Posicao Fantasma::getPosicao() const
{
    return this->posicao;
}

int Fantasma::getX() const
{
    return this->posicao.getX();
}

int Fantasma::getY() const
{
    return this->posicao.getY();
}

void Fantasma::mover(const Map &mapa)
{
    static std::mt19937 gerador(std::random_device{}()); // NOSONAR
    std::uniform_int_distribution distribuicao(0, 3);

    constexpr std::array direcoes{std::array{0, -1}, std::array{0, 1}, std::array{-1, 0},
                                  std::array{1, 0}};

    const int direcao = distribuicao(gerador);

    const int novoX = this->posicao.getX() + direcoes[direcao][0];
    const int novoY = this->posicao.getY() + direcoes[direcao][1];

    if (mapa.isWalkable(novoX, novoY))
    {
        this->posicao = Posicao{novoX, novoY};
    }
}
