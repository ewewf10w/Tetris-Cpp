#include <iostream>
#include <locale>
#include <conio.h>
#include "Tetromino.h"
#include "Board.h"
#include "Game.h"
#include "ShapeLoader.h"
#include <Windows.h>


int main() {
    std::setlocale(LC_ALL, "Russian");

    auto shapes = ShapeLoader::LoadFromFile("shapes.txt");
    char choice;

    do {
        system("cls");
        std::cout << "=== TETRIS ===\n";
        std::cout << "1. Играть\n2. Фигуры\n3. Выход\n";
        choice = _getch();

        switch (choice) {
        case '1': {
            system("cls");
            Game game(10, 20, shapes);
            game.Run();
            break;
        }
        case '2':
            system("cls");
            for (size_t i = 0; i < shapes.size(); i++) {
                std::cout << "Фигура " << i + 1 << ":\n";
                shapes[i].Print();
                std::cout << "-----\n";
            }
            std::cout << "Нажмите любую клавишу...";
            _getch();
            break;
        case '3':
            std::cout << "Выход из игры\n";
            break;
        default:
            std::cout << "Неверный выбор\n";
            _getch();
        }
    } while (choice != '3');

    return 0;
}
