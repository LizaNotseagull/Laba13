// Задача STL3Alg23: инвертировать первую половину L1 (swap_ranges + обратные итераторы) и вторую половину L2 (reverse)

#include "utils.h"
#include <iostream>
#include <list>
#include <algorithm>
#include <fstream>
#include <iterator>
#include <vector>

void task_STL3Alg23() {
    std::cout << "\n=== STL3Alg23 ===\n";

    int n1, n2;
    // ввод размера L1 с проверкой кратности 4
    do {
        n1 = safeInputInt("Введите количество элементов для L1 (кратно 4): ");
        if (n1 <= 0 || n1 % 4 != 0) std::cout << "Ошибка: положительное и кратное 4.\n";
    } while (n1 <= 0 || n1 % 4 != 0);
    // ввод размера L2 с проверкой кратности 4
    do {
        n2 = safeInputInt("Введите количество элементов для L2 (кратно 4): ");
        if (n2 <= 0 || n2 % 4 != 0) std::cout << "Ошибка: положительное и кратное 4.\n";
    } while (n2 <= 0 || n2 % 4 != 0);

    std::cout << "Выберите способ заполнения списков:\n";
    std::cout << "1 - Ручной ввод\n";
    std::cout << "2 - Случайные числа\n";
    std::cout << "3 - Из файла (сначала элементы L1, затем L2)\n";
    int method;
    do {
        method = safeInputInt("Ваш выбор: ");
        if (method < 1 || method > 3) std::cout << "Выберите 1, 2 или 3.\n";
    } while (method < 1 || method > 3);

    std::list<int> L1, L2;                     // объявляем два списка

    if (method == 1) {
        std::cout << "Введите " << n1 << " целых чисел для L1:\n";
        for (int i = 0; i < n1; ++i) L1.push_back(safeInputInt(""));
        std::cout << "Введите " << n2 << " целых чисел для L2:\n";
        for (int i = 0; i < n2; ++i) L2.push_back(safeInputInt(""));
    }
    else if (method == 2) {
        int minVal = safeInputInt("Введите минимальное значение: ");
        int maxVal = safeInputInt("Введите максимальное значение: ");
        if (minVal > maxVal) std::swap(minVal, maxVal);
        for (int i = 0; i < n1; ++i) L1.push_back(generateRandomInt(minVal, maxVal));
        for (int i = 0; i < n2; ++i) L2.push_back(generateRandomInt(minVal, maxVal));
        std::cout << "Сгенерированный L1: ";
        for (std::list<int>::iterator it = L1.begin(); it != L1.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\nСгенерированный L2: ";
        for (std::list<int>::iterator it = L2.begin(); it != L2.end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
    }
    else {
        std::string filename;
        std::cout << "Имя файла: ";
        std::getline(std::cin, filename);
        std::ifstream fin(filename);
        if (!fin) {
            std::cerr << "Ошибка открытия файла.\n";
            return;
        }
        std::istream_iterator<int> it(fin), end;
        std::vector<int> all(it, end);
        fin.close();
        if ((int)all.size() < n1 + n2) {
            std::cerr << "Ошибка: в файле недостаточно элементов (нужно " << n1 + n2 << ").\n";
            return;
        }
        // первые n1 элементов – в L1, следующие n2 – в L2
        for (int i = 0; i < n1; ++i) L1.push_back(all[i]);
        for (int i = n1; i < n1 + n2; ++i) L2.push_back(all[i]);
        std::cout << "Данные загружены из файла.\n";
    }

    std::cout << "Исходный L1: ";
    for (std::list<int>::iterator it = L1.begin(); it != L1.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\nИсходный L2: ";
    for (std::list<int>::iterator it = L2.begin(); it != L2.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    //  Преобразование L1 инвертировать первую половину с помощью swap_ranges
    int half1 = n1 / 2;                        // размер первой половины
    auto first_half_begin = L1.begin();        // итератор на начало первой половины
    auto first_half_end = first_half_begin;
    std::advance(first_half_end, half1);       // first_half_end указывает на конец первой половины

    // Создаём временную копию первой половины
    std::list<int> first_half_copy(first_half_begin, first_half_end);

    // Обмениваем исходную первую половину с обратным порядком копии
    std::swap_ranges(first_half_begin, first_half_end,
        std::make_reverse_iterator(first_half_copy.end()));
    // make_reverse_iterator(first_half_copy.end()) – обратный итератор на последний элемент копии
    // swap_ranges обменивает элементы исходной половины с элементами копии, идущими в обратном порядке,

    // Преобразование L2 инвертировать вторую половину с помощью reverse
    int half2 = n2 / 2;
    auto second_half_start = L2.begin();
    std::advance(second_half_start, half2);    // итератор на начало второй половины
    std::reverse(second_half_start, L2.end()); // инвертируем вторую половину

    std::cout << "После преобразования:\nL1: ";
    for (std::list<int>::iterator it = L1.begin(); it != L1.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\nL2: ";
    for (std::list<int>::iterator it = L2.begin(); it != L2.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}