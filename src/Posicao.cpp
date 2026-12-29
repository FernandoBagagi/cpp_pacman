#include "Posicao.hpp"

Posicao::Posicao(int x, int y) : x(x), y(y) // NOLINT(bugprone-easily-swappable-parameters)
{
}

int Posicao::getX() const
{
    return x;
}

int Posicao::getY() const
{
    return y;
}

int Posicao::compare(Posicao outra) const
{
    if (x != outra.x)
    {
        return x < outra.x ? -1 : 1;
    }

    if (y != outra.y)
    {
        return y < outra.y ? -1 : 1;
    }

    return 0;
}
