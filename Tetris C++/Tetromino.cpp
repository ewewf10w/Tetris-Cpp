#include "Tetromino.h"
#include <iostream> 

Tetromino::Tetromino(const std::vector<std::string>& data) {
    shape = data;
    posX = 0;
    posY = 0;
}

int Tetromino::GetWidth() const {
    int w = 0;
    for (const auto& row : shape) {
        if ((int)row.size() > w) w = row.size();
    }
    return w;
}

int Tetromino::GetHeight() const{
    return shape.size();
}

char Tetromino::GetCell(int x, int y) const{
    if (y < 0 || y >= (int)shape.size()) return ' ';
    if (x < 0 || x >= (int)shape[y].size()) return ' ';
    return shape[y][x];
}


void Tetromino::SetPosition(int x, int y) {
    posX = x;
    posY = y;
}

int Tetromino::GetX() const{
    return posX;
}

int Tetromino::GetY() const{
    return posY;
}

void Tetromino::Print() {
    for (int y = 0; y < GetHeight(); y++) {
        for (int x = 0; x < GetWidth(); x++) {
            std::cout << GetCell(x, y);
        }
        std::cout << "\n";
    }
}
void Tetromino::Rotate() {
    if (shape.empty()) return;

    int w = this->GetWidth();
    int h = shape.size();

    std::vector<std::string> normalizedShape = shape;
    for (auto& row : normalizedShape)
        while (row.size() < w)
            row += ' ';

    std::vector<std::string> newShape(w, std::string(h, ' '));

    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            newShape[x][h - 1 - y] = normalizedShape[y][x];

    shape = newShape;
}


