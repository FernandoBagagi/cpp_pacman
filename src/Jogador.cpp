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
    return this->posicao.x;
}

int Jogador::getY() const
{
    return this->posicao.y;
}

void Jogador::mover(int deslocamentoX, int deslocamentoY)
{
    this->posicao.x += deslocamentoX;
    this->posicao.y += deslocamentoY;
}

void Jogador::reset(Posicao novaPosicao)
{
    this->posicao = novaPosicao;
}
