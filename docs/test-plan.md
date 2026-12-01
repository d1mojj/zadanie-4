# План тестирования

Программа: расчёт дозаправки самолёта в точке B на маршруте A → B → C.

Обозначения: самолёт №1 — бак 300 л; самолёт №2 — бак 1000 л + временный бак 100 л.

## Модуль calculation — функция `getConsumption(plane, weight)`

| № | Сценарий | Входные данные | Ожидаемый результат | Тип | Тест |
|---|----------|----------------|---------------------|-----|------|
| 1 | Обычный груз, самолёт 1 | plane=1, weight=500 | 1 л/км | Позитивный | `Consumption_Plane1_Weight500_Returns1` |
| 2 | Обычный груз, самолёт 2 | plane=2, weight=1500 | 4 л/км | Позитивный | `Consumption_Plane2_Weight1500_Returns4` |
| 3 | Груз 0 кг | plane=1, weight=0 | 1 л/км | Граничный | `Consumption_Plane1_Weight0_Returns1` |
| 4 | Ровно на границе 750 кг | plane=1, weight=750 | 1 л/км | Граничный | `Consumption_Plane1_Weight750_Returns1` |
| 5 | Сразу после границы | plane=1, weight=751 | 4 л/км | Граничный | `Consumption_Plane1_Weight751_Returns4` |
| 6 | Максимальный груз, самолёт 1 | plane=1, weight=2000 | 7 л/км | Граничный | `Consumption_Plane1_Weight2000_Returns7` |
| 7 | Максимальный груз, самолёт 2 | plane=2, weight=3000 | 6 л/км | Граничный | `Consumption_Plane2_Weight3000_Returns6` |
| 8 | Перегруз, самолёт 1 | plane=1, weight=2001 | 0 (не поднимет) | Негативный | `Consumption_Plane1_Weight2001_Returns0` |
| 9 | Перегруз, самолёт 2 | plane=2, weight=3001 | 0 (не поднимет) | Негативный | `Consumption_Plane2_Weight3001_Returns0` |
| 10 | Несуществующий самолёт | plane=3, weight=500 | 0 | Негативный | `Consumption_Plane3_Returns0` |

## Модуль calculation — функция `calcRefuel(plane, distAB, distBC, weight)`

| № | Сценарий | Входные данные | Ожидаемый результат | Тип | Тест |
|---|----------|----------------|---------------------|-----|------|
| 11 | Нужна дозаправка, самолёт 2 | 2, 300, 400, 500 | 300 л | Позитивный | `Refuel_Plane2_AB300_BC400_Returns300` |
| 12 | Нужна дозаправка, самолёт 1 | 1, 100, 250, 500 | 50 л | Позитивный | `Refuel_Plane1_AB100_BC250_Returns50` |
| 13 | Топлива хватает без дозаправки | 1, 100, 200, 500 | 0 л | Позитивный | `Refuel_Plane1_EnoughFuel_Returns0` |
| 14 | Нулевые расстояния и вес | 1, 0, 0, 0 | 0 л | Граничный | `Refuel_Plane1_ZeroDistances_Returns0` |
| 15 | Каждый участок — ровно полный бак | 1, 300, 300, 500 | 300 л | Граничный | `Refuel_Plane1_FullTankOnBothLegs_Returns300` |
| 16 | A→B ровно на оба бака (1100 л) | 2, 550, 100, 500 | 200 л | Граничный | `Refuel_Plane2_AB_UsesBothTanksExactly_Returns200` |
| 17 | Остаток во временном баке тратится на B→C | 2, 20, 530, 500 | 0 л | Граничный | `Refuel_Plane2_ExtraTankLeftover_Returns0` |
| 18 | Перегруз, самолёт 1 | 1, 100, 100, 2500 | CANNOT_LIFT | Негативный | `Refuel_Plane1_TooHeavy_ReturnsCannotLift` |
| 19 | Перегруз, самолёт 2 | 2, 100, 100, 3001 | CANNOT_LIFT | Негативный | `Refuel_Plane2_TooHeavy_ReturnsCannotLift` |
| 20 | Не долетит до B, самолёт 1 | 1, 301, 0, 500 | CANNOT_REACH_B | Негативный | `Refuel_Plane1_AB301_ReturnsCannotReachB` |
| 21 | Не долетит до B, самолёт 2 | 2, 551, 0, 500 | CANNOT_REACH_B | Негативный | `Refuel_Plane2_AB551_ReturnsCannotReachB` |
| 22 | Не хватит бака на B→C | 1, 100, 301, 500 | CANNOT_REACH_C | Негативный | `Refuel_Plane1_BC301_ReturnsCannotReachC` |

## Модуль input — функции проверки

| № | Сценарий | Входные данные | Ожидаемый результат | Тип | Тест |
|---|----------|----------------|---------------------|-----|------|
| 23 | Самолёт 1 | isValidPlane(1) | true | Позитивный | `Input_Plane1_IsValid` |
| 24 | Самолёт 2 | isValidPlane(2) | true | Позитивный | `Input_Plane2_IsValid` |
| 25 | Обычное число | isValidNumber(100) | true | Позитивный | `Input_Number100_IsValid` |
| 26 | Ноль | isValidNumber(0) | true | Граничный | `Input_Number0_IsValid` |
| 27 | Самолёт 0 | isValidPlane(0) | false | Негативный | `Input_Plane0_IsNotValid` |
| 28 | Самолёт 3 | isValidPlane(3) | false | Негативный | `Input_Plane3_IsNotValid` |
| 29 | Отрицательное число | isValidNumber(-1) | false | Негативный | `Input_NegativeNumber_IsNotValid` |

## Результат запуска

```
Всего тестов: 29
     Пройдено: 29
```
