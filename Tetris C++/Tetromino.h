#ifndef TETROMINO_H
#define TETROMINO_H

#include <vector>
#include <string>

class Tetromino {
private:
    std::vector<std::string> shape;
    int posX;
    int posY;

public:
    Tetromino() : posX(0), posY(0) {}
    Tetromino(const std::vector<std::string>& data);

    int GetWidth() const;
    int GetHeight() const;

    char GetCell(int x, int y) const;

    void SetPosition(int x, int y);
    int GetX() const;
    int GetY() const;

    void Print();
    void Rotate();
};

#endif


