## 1. Contexto e Visão do Projeto

- **Nome do Projeto:** cpp_pacman
- **Tipo:** Jogo de Pac-Man no terminal
- **Versão do C++:** CMake C++17 
- **Compilador:** GCC 13.3.0
- **Objetivo Principal:** Projeto pessoal para estudo sobre funcionamento de jogos

---

## 2. Estrutura

```text
pacman/
├── .vscode/
│   └── settings.json # 
├── build/            # arquivos gerados
├── include/          # Headers
│   ├── Jogo.hpp      # Coordena o ciclo de vida, o estado e as regras do jogo
│   ├── Mapa.hpp      # Gerencia o labirinto e as pastilhas
│   ├── Posicao.hpp   # Representa as coordenadas de uma posição no labirinto
│   ├── Jogador.hpp   # Gerencia a posição e a movimentação do jogador
│   └── Fantasma.hpp  # Gerencia a posição, a movimentação e o comportamento do fantasma
├── src/              # Pasta de implementação dos headers
│   ├── Jogo.cpp
│   ├── Mapa.cpp
│   ├── Jogador.cpp
│   ├── Posicao.cpp
│   └── Fantasma.cpp
├── .clang-format     # Regras de formatação
├── .clang-tidy       # Regras de lint
├── .gitignore        # Modificar somente se o usuário permitir! Leitura/escrita dos diretorios/arquivos que estão no gitignore somente com autorização do usuário.
├── AGENTS.md         # Diretrizes para Agentes de IA. Modifique sempre que houver mudança na estrutura de pastas ou da regra de negócio.
├── CMakeLists.txt    # Configurações de build do CMake
└── main.cpp          # Ciclo principal do jogo
```

---

## 3. Modelo de estado e regras

### Classes
- As classes devem ser modulares, encapsuladas e seguir o princípio da responsabilidade única (SRP). Separar declarações (.hpp) de implementações (.cpp).
- Exceção: operadores de comparação podem ser definidos como `friend` dentro da classe (hidden friend), desde que apenas deleguem a lógica para um método `compare`, declarado no `.hpp` e implementado no `.cpp`. Para `operator==`, usar `compare(...) == 0`; o método deve retornar zero somente quando os objetos forem iguais.

### Regras do jogo
- O jogador inicia na posição (1,1), com três vidas.
- O fantasma inicia na posição (19,5).
- No labirinto: `#` representa parede, `.` pastilha, espaço corredor vazio.
- O jogador utiliza WASD para movimentação e Q para encerrar a partida.
- Cada evento de movimentação desloca o jogador uma célula, sem direção persistente.
- Nenhum personagem pode atravessar paredes ou ultrapassar os limites do labirinto.
- Cada pastilha consumida soma um ponto, incluindo a pastilha da posição inicial.
- Pastilhas consumidas não podem ser coletadas novamente.
- O fantasma movimenta-se autonomamente, em direções aleatórias, a cada 300 ms.
- O fantasma não consome pastilhas nem persegue o jogador nesta versão.
- A colisão com o fantasma reduz uma vida e reposiciona somente o jogador.
- Perder uma vida não reinicia o labirinto, a pontuação, o fantasma ou o cronômetro.
- A vitória ocorre quando todas as pastilhas são consumidas.
- A derrota ocorre quando todas as vidas são perdidas.
- Em caso de vitória e derrota simultâneas, a derrota tem prioridade.
- Encerrar voluntariamente a partida não caracteriza vitória nem derrota.

### Renderização e execução
- O jogo utiliza ncurses para interação e renderização no terminal.
- O terminal representa o estado do jogo, mas nunca é sua fonte.
- Paredes (#), pastilhas (.), corredores vazios ( ), jogador (P) e fantasma (G) devem ser visualmente distinguíveis.
- Exibir pontuação, vidas restantes e tempo decorrido no formato SS.mmm.
- O game loop deve ser não bloqueante, com aproximadamente 60 atualizações por segundo.
- A movimentação do fantasma deve ser independente da entrada do jogador e da frequência de renderização.

### Idioma e Nomenclatura do Código (pt-BR)
- **Convenção de Idioma:** Exceto os nomes de funções/classes nativos, que devem ser mantidos para compatibilidade, os demais nomes devem ser em **Português do Brasil (pt-BR)**.
- **Convenções preservadas:** Manter prefixos convencionais como `get` e nomes convencionais como `reset`; traduzir o nome do atributo quando aplicável, como em `getPosicao`.
- **Formatação de Nomes:**
  - Use **snake_case** para nomes relacionados a paradigmas que não seja orientação a objetos.
  - Use **PascalCase** e **CamelCase** para nomes relacionados à orientação a objetos.

## 4. Compilação e testes

### Segurança e permissões

- Executar todos os comandos e testes exclusivamente dentro do sandbox do Codex e do workspace autorizado.
- Utilizar `build/` exclusivamente para artefatos de compilação e testes.
- Não acessar arquivos externos ao workspace, exceto dependências e ferramentas do sistema disponibilizadas pelo sandbox.
- Não instalar dependências, não utilizar `sudo`, não acessar a rede, não alterar configurações do ambiente ou contornar restrições do sandbox.
- Solicitar autorização antes de criar ou modificar arquivos-fonte, testes ou configurações do projeto.
- Caso exista alguma restrição, interromper a operação afetada e informar o impedimento.

### Compilação

Executar na raiz do projeto:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

Verificar e reportar erros e warnings de compilação.

### Testes automatizados

O projeto inicialmente não possui infraestrutura de testes.

- Propor e, mediante autorização, implementar testes em C++17 utilizando CTest, sem dependências externas adicionais. Realize a maior cobertura possível.
- Utilizar PTY para testes de integração com ncurses, sempre com timeout.
- Priorizar testes determinísticos e independentes da interação humana. Crie relatório desses testes.

Executar:

```sh
ctest --test-dir build --output-on-failure
```

A ausência de testes não significa aprovação.

### Testes manuais

Identificar comportamentos que dependam de validação humana, como renderização, responsividade do teclado e jogabilidade. Solicitar ao usuário a execução desses testes quando necessário.

### Rastreabilidade

Apresentar um relatório ao final de cada execução contendo:

- Identificador e objetivo de cada teste.
- Resultado esperado e resultado obtido.
- Status: PASS, FAIL, BLOCKED ou NOT RUN.
- Erros e warnings.
- Arquivos criados ou modificados.
- Funcionalidades verificadas.

Nunca declarar uma funcionalidade validada sem evidências de execução. Não corrigir problemas encontrados sem autorização do usuário.
