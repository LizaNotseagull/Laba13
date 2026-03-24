#include "utils.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <iterator>

void task_STL3Alg8() {
    std::cout << "\n    STL3Alg8    \n";

    int K;
    do {
        K = safeInputInt("Введите K (>0): ");
        if (K <= 0) std::cout << "K должно быть положительным.\n";
    } while (K <= 0);

    int n;
    do {
        n = safeInputInt("Введите размер вектора: ");
        if (n <= 0) std::cout << "Размер должен быть положительным.\n";
    } while (n <= 0);

    std::vector<int> V;

    std::cout << "Выберите способ заполнения:\n";
    std::cout << "1 - Ручной ввод\n";
    std::cout << "2 - Случайные числа (0 или 1)\n";
    std::cout << "3 - Из файла\n";
    int method;
    do {
        method = safeInputInt("Ваш выбор: ");
        if (method < 1 || method > 3) std::cout << "Выберите 1, 2 или 3.\n";
    } while (method < 1 || method > 3);

    if (method == 1) {
        std::cout << "Введите " << n << " элементов (только 0 или 1):\n";
        for (int i = 0; i < n; ++i) {
            int x;
            do {
                x = safeInputInt("");
                if (x != 0 && x != 1)
                    std::cout << "Ошибка: только 0 или 1.\n";
            } while (x != 0 && x != 1);
            V.push_back(x);
        }
    }
    else if (method == 2) {
        for (int i = 0; i < n; ++i) {
            V.push_back(generateRandomInt(0, 1));
        }
        std::cout << "Сгенерированный вектор: ";
        for (size_t i = 0; i < V.size(); ++i) {
            std::cout << V[i] << " ";
        }
        std::cout << std::endl;
    }
    else {
        std::string filename;
        std::cout << "Имя файла: ";
        std::getline(std::cin, filename);
        std::ifstream fin(filename);
        if (!fin) {
            std::cerr << "Ошибка открытия файла: " << filename << std::endl;
            return;
        }
        std::istream_iterator<int> it(fin), end;
        V.assign(it, end);
        fin.close();

        if ((int)V.size() != n) {
            std::cerr << "Ошибка: в файле " << V.size() << " элементов, нужно " << n << ".\n";
            return;
        }

        // Проверка, что все элементы равны 0 или 1
        bool all_valid = true;
        for (size_t i = 0; i < V.size(); ++i) {
            if (V[i] != 0 && V[i] != 1) {
                std::cerr << "Ошибка: элемент с индексом " << i << " = " << V[i] << " не является 0 или 1.\n";
                all_valid = false;
                break;
            }
        }
        if (!all_valid) return;

        std::cout << "Данные загружены из файла.\n";
    }

    std::cout << "Исходный вектор: ";
    for (size_t i = 0; i < V.size(); ++i) {
        std::cout << V[i] << " ";
    }
    std::cout << std::endl;

    // Поиск последнего набора из K нулей с помощью обратных итераторов
    auto R = std::search_n(V.rbegin(), V.rend(), K, 0);
    if (R != V.rend()) {
        auto start = (R + K).base();
        V.erase(start, start + K);
        std::cout << "После удаления: ";
        for (size_t i = 0; i < V.size(); ++i) {
            std::cout << V[i] << " ";
        }
        std::cout << std::endl;
    }
    else {
        std::cout << "Набор из " << K << " нулей не найден. Вектор не изменён.\n";
    }
}