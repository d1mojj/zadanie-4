// input.h - модуль ВВОДА и ПРОВЕРКИ данных

#pragma once

#include <string>

// Проверки (их удобно тестировать - они ничего не спрашивают у пользователя)
bool isValidPlane(int plane);    // true, если самолёт 1 или 2
bool isValidNumber(double value); // true, если число не отрицательное

// Ввод с клавиатуры. Спрашивают снова, пока не введут правильное значение.
int inputPlane();
double inputNumber(std::string text);
