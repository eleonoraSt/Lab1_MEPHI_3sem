#ifndef INTFUNCS_H
#define INTFUNCS_H

#include <string>

/* Функции для работы со множествами целых чисел для основной программы, а также для тестирования.*/

int intCmp(int a, int b);

int countReduce(int initial, int x);

std::string intToString(int x);

int intFromString(std::string str);

#endif // INTFUNCS_H
