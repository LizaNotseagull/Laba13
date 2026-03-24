// Задача STL3Alg61: получить дек D из пар соседних слов списка L,
// каждый элемент D = первая буква левого слова + последняя буква правого.
// Используется adjacent_difference, back_inserter, erase.
#include "utils.h"
#include "Header1.h"
#include <iostream>
#include <list>
#include <deque>
#include <string>
#include <algorithm>
#include <iterator>
#include <numeric>   // для adjacent_difference
#include <fstream>
#include <vector>

void task_STL3Alg61() {
    std::cout << "\n    STL3Alg61    \n";
    int n;
    do {
        n = safeInputInt("Введите количество слов (минимум 2): ");
        if (n < 2) std::cout << "Ошибка: нужно хотя бы 2 слова.\n";
    } while (n < 2);

    std::list<std::string> L;                  // исходный список слов

    std::cout << "Выберите способ заполнения:\n";
    std::cout << "1 - Ручной ввод\n";
    std::cout << "2 - Случайные слова (из набора)\n";
    std::cout << "3 - Из файла\n";
    int method;
    do {
        method = safeInputInt("Ваш выбор: ");
        if (method < 1 || method > 3) std::cout << "Выберите 1, 2 или 3.\n";
    } while (method < 1 || method > 3);

    if (method == 1) {
        std::cout << "Введите " << n << " английских слов (без пробелов):\n";
        for (int i = 0; i < n; ++i) {
            std::string s;
            do {
                std::cout << "Слово " << i + 1 << ": ";
                std::cin >> s;
                if (s.empty()) {
                    std::cout << "Ошибка: слово не может быть пустым.\n";
                    continue;
                }
                break;
            } while (true);
            L.push_back(s);                    // добавляем слово в список
        }
    }
    else if (method == 2) {                    // случайные слова из фиксированного набора
        const std::string words[] = { "APPLE", "BANANA", "CHERRY", "DOG", "CAT", "FOX", "GOAT", "HAT", "IGLOO", "JAZZI" , "ABC", "DEF", "KLM", "XYZ" };
        int numWords = sizeof(words) / sizeof(words[0]);
        for (int i = 0; i < n; ++i) {
            L.push_back(words[generateRandomInt(0, numWords - 1)]);
        }
        std::cout << "Сгенерированный список: ";
        for (const auto& w : L) std::cout << w << " ";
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
        std::string word;
        int count = 0;
        while (fin >> word && count < n) {
            L.push_back(word);
            ++count;
        }
        fin.close();
        if (count != n) {
            std::cerr << "Ошибка: в файле " << count << " слов, нужно " << n << ".\n";
            return;
        }
        std::cout << "Данные загружены из файла.\n";
    }

    std::cout << "Исходный список слов: ";
    for (const auto& s : L) std::cout << s << " ";
    std::cout << std::endl;

    std::deque<std::string> D;                 // дек рез

    // Копируем список в вектор избежать проблем с порядком итераторов в adjacent_difference
    std::vector<std::string> vec(L.begin(), L.end());


    // adjacent_difference для каждой пары (cur, prev) вычисляем рез
    std::adjacent_difference(vec.begin(), vec.end(),
        std::back_inserter(D),                // вставляем в конец дека
        STL61());

    // Первый элемент дека (копия первого слова) удалить его (по условию)
    if (!D.empty()) D.erase(D.begin());

    std::cout << "Полученный дек: ";
    for (const auto& s : D) std::cout << s << " ";
    std::cout << std::endl;
}