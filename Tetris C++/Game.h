#pragma once
#include <vector>
#include "Board.h"
#include "Tetromino.h"

class Game {
private:
    Board board;
    Tetromino current;
    std::vector<Tetromino> shapes;
    int score;
    int level;
    int linesClearedTotal;
    int baseSpeed = 50;
    int linesForNextLvl = 10;

    int GetSpeed() const;

public:
    Game(int width, int height, const std::vector<Tetromino>& shapes);
    void Run(); 
    bool SpawnTetromino();
    int GetScore() const { return score; }
};
