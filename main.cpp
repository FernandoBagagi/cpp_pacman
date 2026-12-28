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

    bool running = true;

    while (running)
    {
        erase();

        const auto &grid = map.getGrid();

        for (int y = 0; y < static_cast<int>(grid.size()); y++)
        {
            mvprintw(y, 0, "%s", grid[y].c_str());
        }

        mvaddch(player.getY(), player.getX(), 'P');

        refresh();

        int key = getch();
        int dx = 0;
        int dy = 0;

        switch (key)
        {
        case 'w':
            dy = -1;
            break;
        case 's':
            dy = 1;
            break;
        case 'a':
            dx = -1;
            break;
        case 'd':
            dx = 1;
            break;
        case 'q':
            running = false;
            break;
        }

        if (map.isWalkable(player.getX() + dx, player.getY() + dy))
        {
            player.move(dx, dy);
        }
    }

    endwin();

    return 0;
}