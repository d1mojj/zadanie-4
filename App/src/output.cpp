// output.cpp - РЕАЛИЗАЦИЯ модуля вывода

#include "output.h"
#include "calculation.h" // нужны коды ошибок CANNOT_LIFT и др.
#include <iostream>
using namespace std;

void printResult(double refuel)
{
    if (refuel == CANNOT_LIFT)
    {
        cout << "Самолёт не поднимет такой груз. Полёт невозможен!" << endl;
    }
    else if (refuel == CANNOT_REACH_B)
    {
        cout << "Не хватит топлива долететь от A до B. Полёт невозможен!" << endl;
    }
    else if (refuel == CANNOT_REACH_C)
    {
        cout << "Не хватит бака долететь от B до C. Полёт невозможен!" << endl;
    }
    else
    {
        cout << "Минимум топлива для дозаправки в точке B: " << refuel << " л" << endl;
    }
}
