// calculation.cpp - РЕАЛИЗАЦИЯ модуля вычислений

#include "calculation.h"

// Данные о самолётах храним в массивах.
// Индекс 0 - самолёт №1, индекс 1 - самолёт №2.
double tank[2] = { 300, 1000 }; // ёмкость основного бака

double weightLimits1[3] = { 750, 1500, 2000 }; // самолёт №1: до какого веса (кг)
double fuelPerKm1[3]    = { 1,   4,    7    }; // и сколько литров на 1 км

double weightLimits2[3] = { 1000, 2000, 3000 }; // самолёт №2
double fuelPerKm2[3]    = { 2,    4,    6    };

double extraTank = 100; // временный бак (есть только у самолёта №2)

double getConsumption(int plane, double weight)
{
    if (plane != 1 && plane != 2)
    {
        return 0; // такого самолёта нет
    }

    // Копируем данные выбранного самолёта в общие массивы
    double weightLimits[3];
    double fuelPerKm[3];

    for (int i = 0; i < 3; i++)
    {
        if (plane == 1)
        {
            weightLimits[i] = weightLimits1[i];
            fuelPerKm[i] = fuelPerKm1[i];
        }
        else
        {
            weightLimits[i] = weightLimits2[i];
            fuelPerKm[i] = fuelPerKm2[i];
        }
    }

    // Ищем, в какой диапазон попадает вес
    for (int i = 0; i < 3; i++)
    {
        if (weight <= weightLimits[i])
        {
            return fuelPerKm[i];
        }
    }

    return 0; // груз тяжелее всех ограничений - не поднимет
}

double calcRefuel(int plane, double distAB, double distBC, double weight)
{
    double consumption = getConsumption(plane, weight);
    if (consumption == 0)
    {
        return CANNOT_LIFT;
    }

    // Сколько топлива нужно на каждый участок
    double fuelAB = distAB * consumption;
    double fuelBC = distBC * consumption;

    double mainTank = tank[plane - 1]; // plane = 1 -> tank[0], plane = 2 -> tank[1]
    double extra = 0;
    if (plane == 2)
    {
        extra = extraTank;
    }

    // --- Участок A -> B ---
    // Вылетаем с полным основным баком (+ временный бак у самолёта №2)
    if (fuelAB > mainTank + extra)
    {
        return CANNOT_REACH_B;
    }

    // Сначала тратим временный бак, потом основной
    double extraLeft; // сколько осталось во временном баке в точке B
    double mainLeft;  // сколько осталось в основном баке в точке B

    if (fuelAB <= extra)
    {
        extraLeft = extra - fuelAB;
        mainLeft = mainTank;
    }
    else
    {
        extraLeft = 0;
        mainLeft = mainTank - (fuelAB - extra);
    }

    // --- Участок B -> C ---
    // Временный бак долить нельзя, но остаток в нём можно потратить.
    double needFromMain = fuelBC - extraLeft;
    if (needFromMain < 0)
    {
        needFromMain = 0;
    }

    if (needFromMain > mainTank)
    {
        return CANNOT_REACH_C;
    }

    // Сколько долить в точке B
    double refuel = needFromMain - mainLeft;
    if (refuel < 0)
    {
        refuel = 0; // топлива и так хватает
    }

    return refuel;
}
