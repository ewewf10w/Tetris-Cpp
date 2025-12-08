#include "Board.h"
#include <iostream>
#include <windows.h>

Board::Board(int w, int h) : width(w), height(h) {
    grid = new char* [height];
    for (int y = 0; y < height; y++) {
        grid[y] = new char[width];
        for (int x = 0; x < width; x++)
            grid[y][x] = ' ';
    }
}

Board::~Board() {
    for (int y = 0; y < height; y++)
        delete[] grid[y];
    delete[] grid;
}

void GoToXY(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void Board::Clear() {
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            grid[y][x] = ' ';
}

void Board::SetCell(int x, int y, char c) {
    if (x >= 0 && x < width && y >= 0 && y < height)
        grid[y][x] = c;
}

char Board::GetCell(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height)
        return grid[y][x];
    return ' ';
}

bool Board::IsCollision(const Tetromino& t, int newX, int newY) const {
    for (int y = 0; y < t.GetHeight(); y++)
        for (int x = 0; x < t.GetWidth(); x++)
            if (t.GetCell(x, y) != ' ') {
                int fx = newX + x;
                int fy = newY + y;
                if (fx < 0 || fx >= width || fy < 0 || fy >= height)
                    return true;
                if (grid[fy][fx] != ' ')
                    return true;
            }
    return false;
}

void Board::FixTetromino(const Tetromino& t) {
    for (int y = 0; y < t.GetHeight(); y++)
        for (int x = 0; x < t.GetWidth(); x++)
            if (t.GetCell(x, y) != ' ')
                SetCell(t.GetX() + x, t.GetY() + y, t.GetCell(x, y));
}

void Board::Draw(const Tetromino& current) const {
    GoToXY(0, 0);

    std::cout << '+';
    for (int x = 0; x < width; ++x) std::cout << '-';
    std::cout << "+\n";

    for (int y = 0; y < height; ++y) {
        std::cout << '|';

        for (int x = 0; x < width; ++x) {
            char cell = grid[y][x];

            int tx = x - current.GetX();
            int ty = y - current.GetY();

            if (tx >= 0 && tx < current.GetWidth() &&
                ty >= 0 && ty < current.GetHeight()) {

                char tetrominoCell = current.GetCell(tx, ty);
                if (tetrominoCell != ' ') {
                    cell = tetrominoCell;
                }
            }

            std::cout << cell;
        }

        std::cout << "|\n";
    }

    std::cout << '+';
    for (int x = 0; x < width; ++x) std::cout << '-';
    std::cout << "+\n";
}


int Board::ClearFullLines() {
    int linesCleared = 0;

    for (int y = 0; y < height; y++) {
        bool full = true;
        for (int x = 0; x < width; x++) {
            if (grid[y][x] == ' ') {
                full = false;
                break;
            }
        }

        if (full) {
            linesCleared++;
            for (int row = y; row > 0; row--)
                for (int col = 0; col < width; col++)
                    grid[row][col] = grid[row - 1][col];
            for (int col = 0; col < width; col++)
                grid[0][col] = ' ';
        }
    }

    return linesCleared;
}


