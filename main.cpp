#include <iostream>
#include "models/Entidade.h"

int main() {
    Entidade e(1, "Fernando");

    std::cout << e.getNome() << std::endl;

    return 0;
}