#include <iostream>
#include <limits>    
#include "Game.h"
#include <clocale>

int main()
{
    system("chcp 866");          
    setlocale(LC_ALL, "RU"); 

    int choice;
    do {
        {
            Game game;
            game.Start();
        }

        std::cout << "\nХотите сыграть ещё? (1 - да, 0 - нет): ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
    } while (choice == 1);

    std::cout << "Спасибо за игру! До свидания.\n";
    return 0;
}