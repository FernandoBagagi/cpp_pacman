#include "models/Entidade.h"

Entidade::Entidade(int id, std::string nome)
    : id(id), nome(nome) {}

int Entidade::getId() const
{
    return id;
}

std::string Entidade::getNome() const
{
    return nome;
}