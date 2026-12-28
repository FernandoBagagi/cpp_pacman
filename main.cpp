#include <ncurses.h>
#include <thread>
#include <chrono>
#include "Ghost.hpp"
#include "Map.hpp"
#include "Player.hpp"

int main()
{
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE);

    Map map;
    Player player(1, 1);
    Ghost ghost(19, 5);

    bool running = true;
    bool won = false;
    int score = 1;
    int lives = 3;
    auto startTime = std::chrono::steady_clock::now();
    auto lastGhostUpdate = std::chrono::steady_clock::now();

    map.consumePellet(player.getX(), player.getY());

    while (running)
    {
        const auto currentTime = std::chrono::steady_clock::now();

        if (currentTime - lastGhostUpdate >= std::chrono::milliseconds(300))
        {
            ghost.update(map);
            lastGhostUpdate = currentTime;
        }

        erase();

        const auto &grid = map.getGrid();

        for (int y = 0; y < static_cast<int>(grid.size()); y++)
        {
            mvprintw(y, 0, "%s", grid[y].c_str());
        }

        mvprintw(grid.size() + 1, 0, "Score: %d", score);

        const auto elapsed = std::chrono::duration<double>(currentTime - startTime).count();

        mvprintw(grid.size() + 2, 0, "Time: %06.3f s", elapsed);

        mvprintw(grid.size() + 3, 0, "Lives: %d", lives);

        mvaddch(player.getY(), player.getX(), 'P');

        mvaddch(ghost.getY(), ghost.getX(), 'G');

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

        if (running &&
            (dx != 0 || dy != 0) &&
            map.isWalkable(player.getX() + dx, player.getY() + dy))
        {
            player.move(dx, dy);

            if (map.consumePellet(player.getX(), player.getY()))
            {
                score++;
            }
        }

        if (running &&
            player.getX() == ghost.getX() &&
            player.getY() == ghost.getY())
        {
            lives--;

            player.reset(1, 1);

            if (lives == 0)
            {
                running = false;
            }
        }

        if (running && !map.hasPellets())
        {
            won = true;
            running = false;
        }

        std::this_thread::sleep_for(std::chrono::microseconds(16667));
    }

    if (lives == 0 || won)
    {
        erase();
        mvprintw(0, 0, won ? "YOU WIN!" : "GAME OVER");
        mvprintw(1, 0, "Final Score: %d", score);
        mvprintw(3, 0, "Press any key to exit");

        refresh();
        flushinp();
        nodelay(stdscr, FALSE);
        getch();
    }

    endwin();

    return 0;
}