#include "Game.h"
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>

Game::Game(int width, int height, const std::vector<Tetromino>& shapesList)
    : board(width, height), shapes(shapesList), score(0), level (1), linesClearedTotal(0) {
    srand(static_cast<unsigned int>(time(nullptr)));
}

bool Game::SpawnTetromino() {
    current = shapes[rand() % shapes.size()];
    int startX = board.GetWidth() / 2 - current.GetWidth() / 2;
    int startY = 0;
    current.SetPosition(startX, startY);

    return !board.IsCollision(current, startX, startY);
}

int Game::GetSpeed() const {
    int speed = baseSpeed - (level - 1) * 5;
    if (speed < 5) speed = 5;
    return speed;
}

void HideCursor() {
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}

void Game::Run() {
    HideCursor();

    if (!SpawnTetromino()) {
        std::cout << "\nИгра окончена!\n";
        _getch();
        return;
    }

    int tick = 0;
    while (true) {
        board.Draw(current);

        std::cout << "Уровень: " << level << " Очки: " << score << "\n\n";
        std::cout << "Управление:\n";
        std::cout << "[LeftArrow] - Влево [RightArrow] - Вправо\n";
        std::cout << "[UpArrow] - Вращать [DownArrow] - Вниз\n";
        std::cout << "[Space] - Уронить фигуру\n";


        if (_kbhit()) {
            int key = _getch();
            if (key == 224) {
                key = _getch();
                switch (key) {
                case 75:
                    if (!board.IsCollision(current, current.GetX() - 1, current.GetY()))
                        current.SetPosition(current.GetX() - 1, current.GetY());
                    break;
                case 77:
                    if (!board.IsCollision(current, current.GetX() + 1, current.GetY()))
                        current.SetPosition(current.GetX() + 1, current.GetY());
                    break;
                case 80:
                    if (!board.IsCollision(current, current.GetX(), current.GetY() + 1))
                        current.SetPosition(current.GetX(), current.GetY() + 1);
                    break;
                case 72:
                {
                    Tetromino rotated = current;
                    rotated.Rotate();
                    if (!board.IsCollision(rotated, rotated.GetX(), rotated.GetY()))
                        current.Rotate();
                }
                break;
                }
            }
            else if (key == ' ') {
                while (!board.IsCollision(current, current.GetX(), current.GetY() + 1))
                    current.SetPosition(current.GetX(), current.GetY() + 1);
            }
            else if (key == 'q' || key == 'Q') {
                break;
            }
        }

        if (tick % 10 == 0) {
            if (!board.IsCollision(current, current.GetX(), current.GetY() + 1))
                current.SetPosition(current.GetX(), current.GetY() + 1);
            else {
                board.FixTetromino(current);

                int lines = board.ClearFullLines();
                if (lines > 0) {
                    float multiplier = 1.0f;
                    switch (lines) {
                    case 1: multiplier = 1.0f; break;
                    case 2: multiplier = 1.25f; break;
                    case 3: multiplier = 1.5f; break;
                    case 4: multiplier = 2.0f; break;
                    default: multiplier = 2.0f; break;
                    }
                    score += static_cast<int>(lines * 100 * multiplier);
                }

                linesClearedTotal += lines;

                level = linesClearedTotal / linesForNextLvl + 1;

                if (!SpawnTetromino()) {
                    system("cls");
                    board.Draw(current);
                    std::cout << "Уровень: " << level << " Очки: " << score << "\n";
                    std::cout << "\nИгра окончена!\n";
                    _getch();
                    break;
                }
            }
        }

        Sleep(GetSpeed());
        tick++;
    }
}
