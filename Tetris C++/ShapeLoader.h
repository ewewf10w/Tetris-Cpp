#ifndef SHAPELOADER_H
#define SHAPELOADER_H

#include <vector>
#include "Tetromino.h"

class ShapeLoader {
public:
    static std::vector<Tetromino> LoadFromFile(const char* filename);
};

#endif
