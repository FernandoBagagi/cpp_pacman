#include "Game.hpp"
#include <ncurses.h>
#include <thread>

void Game::init()
{
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    nodelay(stdscr, TRUE);

    startTime = Clock::now();
    lastGhostUpdate = startTime;

    map.consumePellet(player.getX(), player.getY());
}

void Game::processInput()
{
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
}

void Game::update()
{
    const auto currentTime = Clock::now();

    if (currentTime - lastGhostUpdate >=std::chrono::milliseconds(300))
    {
        ghost.update(map);
        lastGhostUpdate = currentTime;
    }

    if (player.getX() == ghost.getX() &&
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
}

void Game::render()
{
    erase();

    const auto &grid = map.getGrid();

    for (int y = 0; y < static_cast<int>(grid.size()); y++)
    {
        mvprintw(y, 0, "%s", grid[y].c_str());
    }

    const auto elapsed = std::chrono::duration<double>(Clock::now() - startTime).count();

    mvprintw(grid.size() + 1, 0, "Score: %d", score);
    mvprintw(grid.size() + 2, 0, "Time: %06.3f s", elapsed);
    mvprintw(grid.size() + 3, 0, "Lives: %d", lives);

    mvaddch(player.getY(), player.getX(), 'P');
    mvaddch(ghost.getY(), ghost.getX(), 'G');

    refresh();
}

void Game::finish()
{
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
}

void Game::run()
{
    init();

    while (running)
    {
        processInput();

        if (!running)
        {
            break;
        }

        update();
        render();

        std::this_thread::sleep_for(std::chrono::microseconds(16667));
    }

    finish();
}
