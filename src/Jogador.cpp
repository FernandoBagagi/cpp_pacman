#include "Jogador.hpp"

Jogador::Jogador(Posicao posicao) : posicao(posicao)
{
}

Posicao Jogador::getPosicao() const
{
    return this->posicao;
}

int Jogador::getX() const
{
    return this->posicao.getX();
}

int Jogador::getY() const
{
    return this->posicao.getY();
}

void Jogador::mover(int deslocamentoX, int deslocamentoY)
{
    this->posicao =
        Posicao{this->posicao.getX() + deslocamentoX, this->posicao.getY() + deslocamentoY};
}

void Jogador::reset(Posicao novaPosicao)
{
    this->posicao = novaPosicao;
}
