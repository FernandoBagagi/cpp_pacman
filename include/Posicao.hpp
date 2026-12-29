#pragma once

class Posicao
{
  private:
    int x;
    int y;

  public:
    Posicao(int x, int y);

    int getX() const;
    int getY() const;

    int compare(Posicao) const;

    friend bool operator==(const Posicao &p1, const Posicao &p2)
    {
        return p1.compare(p2) == 0;
    }
};
