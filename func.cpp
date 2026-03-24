#include "utils.h"
#include "Header1.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

int safeInputInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: необходимо ввести целое число. Попробуйте снова.\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}
double safeInputDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: необходимо ввести число. Попробуйте снова.\n";
        }
        else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
    }
}

int generateRandomInt(int min, int max) {
    static bool firstCall = true;
    if (firstCall) {
        std::srand(static_cast<unsigned>(std::time(nullptr)));
        firstCall = false;
    }
    return min + std::rand() % (max - min + 1);
}
