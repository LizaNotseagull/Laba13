// Задача STL3Alg43: перегруппировать список L (чётное количество) в порядке:
// сначала чётные из первой половины, затем все нечётные, затем чётные из второй половины.
// Используется два вызова stable_partition - переупорядочивает элементы в диапазоне так, чтобы все элементы,
// удовлетворяющие заданному условию (предикату), оказались перед элементами, не удовлетворяющими условию.
#include "utils.h"
#include "Header1.h"
#include <iostream>
#include <list>
#include <algorithm>
#include <utility>
#include <fstream>
#include <iterator>
#include <vector>

void task_STL3Alg43() {
    std::cout << "\n    STL3Alg43    \n";
    int n;
    do {
        n = safeInputInt("Введите количество элементов списка (чётное): ");
        if (n <= 0 || n % 2 != 0) std::cout << "Ошибка: положительное и чётное.\n";
    } while (n <= 0 || n % 2 != 0);            // проверка чётности

    std::list<int> L;                          // исходный список

    std::cout << "Выберите способ заполнения:\n";
    std::cout << "1 - Ручной ввод\n";
    std::cout << "2 - Случайные числа\n";
    std::cout << "3 - Из файла\n";
    int method;
    do {
        method = safeInputInt("Ваш выбор: ");
        if (method < 1 || method > 3) std::cout << "Выберите 1, 2 или 3.\n";
    } while (method < 1 || method > 3);

    if (method == 1) {                         // ручной ввод
        std::cout << "Введите " << n << " целых чисел:\n";
        for (int i = 0; i < n; ++i) L.push_back(safeInputInt(""));
    }
    else if (method == 2) {                    // случайная генерация
        int minVal = safeInputInt("Введите минимальное значение: ");
        int maxVal = safeInputInt("Введите максимальное значение: ");
        if (minVal > maxVal) std::swap(minVal, maxVal);
        for (int i = 0; i < n; ++i) L.push_back(generateRandomInt(minVal, maxVal));
        std::cout << "Сгенерированный список: ";
        for (int x : L) std::cout << x << " ";
        std::cout << std::endl;
    }
    else {                                     // чтение из файла
        std::string filename;
        std::cout << "Имя файла: ";
        std::getline(std::cin, filename);
        std::ifstream fin(filename);
        if (!fin) {
            std::cerr << "Ошибка открытия файла: " << filename << std::endl;
            return;
        }
        std::istream_iterator<int> it(fin), end;
        L.assign(it, end);                     // копируем все числа из файла в список
        fin.close();
        if ((int)L.size() != n) {
            std::cerr << "Ошибка: в файле " << L.size() << " элементов, нужно " << n << ".\n";
            return;
        }
        std::cout << "Данные загружены из файла.\n";
    }

    std::cout << "Исходный список: ";
    for (std::list<int>::iterator it = L.begin(); it != L.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // Вспомогательный список пар (значение, принадлежность к первой половине)
    std::list<std::pair<int, bool>> temp;      // создаём список пар
    auto itL = L.begin();                      // итератор по исходному списку
    for (int i = 0; i < n; ++i, ++itL) {
        temp.emplace_back(*itL, i < n / 2);    // добавляем пару значение и true, если элемент из первой половины
    }

    // Первое разбиение
    auto M = std::stable_partition(temp.begin(), temp.end(), First());

    // Второе разбиение 
    std::stable_partition(M, temp.end(), Second());

    // Копируем значения из пар обратно в исходный список
    L.clear();
    for (const auto& p : temp) {
        L.push_back(p.first);                  // добавляем только значение
    }

    std::cout << "Преобразованный список: ";
    for (int x : L) std::cout << x << " ";
    std::cout << std::endl;
}