#include "Jogo.hpp"
#include <ncurses.h>
#include <thread>

void Jogo::inicializar()
{
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE);

    instanteInicial = Clock::now();
    ultimaMovimentacaoFantasma = instanteInicial;

    mapa.consumirPastilha(jogador.getPosicao());
}

void Jogo::processarEntrada()
{
    int tecla = getch();
    int deslocamentoX = 0;
    int deslocamentoY = 0;

    switch (tecla)
    {
    case 'w':
        deslocamentoY = -1;
        break;
    case 's':
        deslocamentoY = 1;
        break;
    case 'a':
        deslocamentoX = -1;
        break;
    case 'd':
        deslocamentoX = 1;
        break;
    case 'q':
        emExecucao = false;
        break;
    default:
        break;
    }

    if (const auto novaPosicao =
            Posicao{jogador.getX() + deslocamentoX, jogador.getY() + deslocamentoY};
        emExecucao && (deslocamentoX != 0 || deslocamentoY != 0) && mapa.isTransitavel(novaPosicao))
    {
        jogador.mover(deslocamentoX, deslocamentoY);

        if (mapa.consumirPastilha(jogador.getPosicao()))
        {
            pontuacao++;
        }
    }
}

void Jogo::atualizarEstado()
{
    if (const auto instanteAtual = Clock::now();
        instanteAtual - ultimaMovimentacaoFantasma >= std::chrono::milliseconds(300))
    {
        fantasma.mover(mapa);
        ultimaMovimentacaoFantasma = instanteAtual;
    }

    if (jogador.getPosicao() == fantasma.getPosicao())
    {
        vidas--;

        jogador.reset();

        if (vidas == 0)
        {
            emExecucao = false;
        }
    }

    if (emExecucao && !mapa.hasPastilhas())
    {
        venceu = true;
        emExecucao = false;
    }
}

void Jogo::rederizar() const
{
    erase();

    const auto &grade = mapa.getGrade();
    const auto quantidadeLinhas = static_cast<int>(grade.size());

    for (int y = 0; y < quantidadeLinhas; y++)
    {
        mvprintw(y, 0, "%s", grade[y].c_str());
    }

    const auto tempoDecorrido =
        std::chrono::duration<double>(Clock::now() - instanteInicial).count();

    mvprintw(quantidadeLinhas + 1, 0, "Score: %d", pontuacao);
    mvprintw(quantidadeLinhas + 2, 0, "Time: %06.3f s", tempoDecorrido);
    mvprintw(quantidadeLinhas + 3, 0, "Lives: %d", vidas);

    mvaddch(jogador.getY(), jogador.getX(), 'P');
    mvaddch(fantasma.getY(), fantasma.getX(), 'G');

    refresh();
}

void Jogo::finalizar() const
{
    if (vidas == 0 || venceu)
    {
        erase();

        mvprintw(0, 0, venceu ? "YOU WIN!" : "GAME OVER");
        mvprintw(1, 0, "Final Score: %d", pontuacao);
        mvprintw(3, 0, "Press any tecla to exit");

        refresh();
        flushinp();
        nodelay(stdscr, FALSE);
        getch();
    }

    endwin();
}

void Jogo::run()
{
    inicializar();

    while (emExecucao)
    {
        processarEntrada();
        atualizarEstado();
        rederizar();

        std::this_thread::sleep_for(std::chrono::microseconds(16667));
    }

    finalizar();
}
