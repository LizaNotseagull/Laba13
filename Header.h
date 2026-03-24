#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <limits>
#include <string>
#include <random>     // для генерации случайных чисел
#include <ctime>      // для инициализации генератора

int safeIntInput(const std::string& prompt, int min, int max = std::numeric_limits<int>::max());
int safeIntInput(const std::string& prompt, int min, bool (*validator)(int));
void clearInput();

void task_STL3Alg8();
void task_STL3Alg23();
void task_STL3Alg43();
void task_STL3Alg61();

#endif