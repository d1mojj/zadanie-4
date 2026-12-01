// input.cpp - РЕАЛИЗАЦИЯ модуля ввода

#include "input.h"
#include <iostream>
using namespace std;

bool isValidPlane(int plane)
{
    return plane == 1 || plane == 2;
}

bool isValidNumber(double value)
{
    return value >= 0;
}

int inputPlane()
{
    int plane;
    while (true) // повторяем, пока не введут правильно
    {
        cout << "Выберите самолёт (1 или 2): ";
        cin >> plane;

        if (!cin.fail() && isValidPlane(plane))
        {
            return plane;
        }

        cout << "Ошибка! Такого самолёта нет." << endl;
        cin.clear();            // сбрасываем ошибку, если ввели буквы
        cin.ignore(1000, '\n'); // выбрасываем неправильный ввод
    }
}

double inputNumber(string text)
{
    double value;
    while (true)
    {
        cout << text;
        cin >> value;

        if (!cin.fail() && isValidNumber(value))
        {
            return value;
        }

        cout << "Ошибка! Введите число не меньше 0." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
}
