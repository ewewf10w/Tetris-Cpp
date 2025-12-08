#include "ShapeLoader.h"
#include <fstream>
#include <string>
#include <iostream>

std::vector<Tetromino> ShapeLoader::LoadFromFile(const char* filename) {
    std::vector<Tetromino> shapes;
    std::ifstream file(filename);

    std::vector<std::string> buffer;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line[0] == '/' && line[1] == '/') {
            continue;
        }
        if (line.empty()) continue;
        
        if (line == "END") {

            if (buffer.size() > 4) {
                std::cout << "Фигура пропущена: высота больше 4\n";
                buffer.clear();
                continue;
            }

            bool tooWide = false;
            for (auto& row : buffer) {
                if (row.size() > 4) {
                    tooWide = true;
                    break;
                }
            }

            if (tooWide) {
                std::cout << "Фигура пропущена: ширина больше 4\n";
                buffer.clear();
                continue;
            }

            if (!buffer.empty()) {
                shapes.push_back(Tetromino(buffer));
            }

            buffer.clear();
        }
        else {
            buffer.push_back(line);
        }
    }

    return shapes;
}
