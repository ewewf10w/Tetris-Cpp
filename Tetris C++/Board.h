#pragma once
#include "Tetromino.h"

class Board {
private:
    int width;
    int height;
    char** grid;

public:
    Board(int w, int h);
    ~Board();

    void Clear();
    void SetCell(int x, int y, char c);
    char GetCell(int x, int y) const;

    void Draw(const Tetromino& current) const;
    bool IsCollision(const Tetromino& t, int newX, int newY) const;
    void FixTetromino(const Tetromino& t);

    int GetWidth() const { return width; }
    int GetHeight() const { return height; }
    int ClearFullLines();
};
