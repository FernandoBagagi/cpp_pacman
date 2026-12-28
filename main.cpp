#include <ncurses.h>
#include "Map.hpp"
#include "Player.hpp"

int main()
{
    initscr();
    noecho();
    cbreak();
    curs_set(0);

    Map map;
    Player player(1, 1);

    const auto &grid = map.getGrid();

    for (int y = 0; y < static_cast<int>(grid.size()); y++)
    {
        mvprintw(y, 0, "%s", grid[y].c_str());
    }

    mvaddch(player.getY(), player.getX(), 'P');

    refresh();
    getch();

    endwin();

    return 0;
}