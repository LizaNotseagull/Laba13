#include "utils.h"
#include "Header.h"
#include <iostream>

int main() {
    std::setlocale(LC_ALL, "RU");
    int choice;
    do {
        std::cout << "\nВыберите задачу (вариант 8):\n";
        std::cout << "1 - STL3Alg8 (удалить последний набор из K нулей в векторе)\n";
        std::cout << "2 - STL3Alg23 (инвертировать первую половину L1 и вторую половину L2)\n";
        std::cout << "3 - STL3Alg43 (перегруппировать список)\n";
        std::cout << "4 - STL3Alg61 (создать дек из пар соседних слов)\n";
        std::cout << "0 - Выход\n";
        choice = safeInputInt("Ваш выбор: ");
        if (choice < 0 || choice > 4) {
            std::cout << "Неверный выбор. Повторите.\n";
            continue;
        }
        switch (choice) {
        case 1: task_STL3Alg8(); break;
        case 2: task_STL3Alg23(); break;
        case 3: task_STL3Alg43(); break;
        case 4: task_STL3Alg61(); break;
        case 0: std::cout << "Программа завершена.\n"; break;
        }
    } while (choice != 0);
    return 0;
}