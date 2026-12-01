// main.cpp - только СЦЕНАРИЙ запуска:
// получить данные -> посчитать -> показать результат.
// Вся логика лежит в модулях папки src.

#include <windows.h> // для SetConsoleOutputCP (русский текст в консоли)
#include "src/input.h"
#include "src/calculation.h"
#include "src/output.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8); // консоль показывает русские буквы
    SetConsoleCP(CP_UTF8);

    // 1. Получаем данные
    int plane = inputPlane();
    double distAB = inputNumber("Расстояние от A до B (км): ");
    double distBC = inputNumber("Расстояние от B до C (км): ");
    double weight = inputNumber("Вес груза (кг): ");

    // 2. Считаем
    double refuel = calcRefuel(plane, distAB, distBC, weight);

    // 3. Выводим результат
    printResult(refuel);

    return 0;
}
