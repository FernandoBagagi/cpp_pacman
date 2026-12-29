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

void Fantasma::mover(const Mapa &mapa)
{
    static std::mt19937 gerador(std::random_device{}()); // NOSONAR
    std::uniform_int_distribution distribuicao(0, 3);

    constexpr std::array direcoes{std::array{0, -1}, //
                                  std::array{0, 1},  //
                                  std::array{-1, 0}, //
                                  std::array{1, 0}};

    const int direcao = distribuicao(gerador);

    const auto novaPosicao = Posicao{this->posicao.getX() + direcoes[direcao][0],
                                     this->posicao.getY() + direcoes[direcao][1]};

    if (mapa.isTransitavel(novaPosicao))
    {
        this->posicao = novaPosicao;
    }
}
