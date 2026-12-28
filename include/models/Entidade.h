#pragma once
#include <string>

class Entidade
{
public:
    Entidade(int id, std::string nome);

    int getId() const;
    std::string getNome() const;

private:
    int id;
    std::string nome;
};