#include <ncurses.h>
#include "Map.hpp"

int main()
{
    initscr();
    noecho();
    cbreak();
    curs_set(0);

    Map map;

    const auto &grid = map.getGrid();

    for (int y = 0; y < static_cast<int>(grid.size()); y++)
    {
        mvprintw(y, 0, "%s", grid[y].c_str());
    }

    refresh();
    getch();

    endwin();

    return 0;
}