// CalculationTests.cpp - тесты модуля вычислений
// Каждый тест устроен по схеме Arrange - Act - Assert:
//   Arrange - готовим входные данные
//   Act     - вызываем функцию
//   Assert  - сравниваем результат с ожидаемым

#include "CppUnitTest.h"
#include "calculation.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace AppTests
{
    // ===== Тесты функции getConsumption (расход топлива по весу) =====
    TEST_CLASS(GetConsumptionTests)
    {
    public:
        TEST_METHOD_INITIALIZE(Setup)
        {
            Logger::WriteMessage(L"Запуск теста getConsumption");
        }

        // --- Позитивные ---
        TEST_METHOD(Consumption_Plane1_Weight500_Returns1)
        {
            int plane = 1;          // Arrange
            double weight = 500;

            double result = getConsumption(plane, weight); // Act

            Assert::AreEqual(1.0, result, 0.001); // Assert
        }

        TEST_METHOD(Consumption_Plane2_Weight1500_Returns4)
        {
            int plane = 2;
            double weight = 1500;

            double result = getConsumption(plane, weight);

            Assert::AreEqual(4.0, result, 0.001);
        }

        // --- Граничные ---
        TEST_METHOD(Consumption_Plane1_Weight0_Returns1)
        {
            double result = getConsumption(1, 0);
            Assert::AreEqual(1.0, result, 0.001);
        }

        TEST_METHOD(Consumption_Plane1_Weight750_Returns1)
        {
            double result = getConsumption(1, 750);
            Assert::AreEqual(1.0, result, 0.001);
        }

        TEST_METHOD(Consumption_Plane1_Weight751_Returns4)
        {
            double result = getConsumption(1, 751);
            Assert::AreEqual(4.0, result, 0.001);
        }

        TEST_METHOD(Consumption_Plane1_Weight2000_Returns7)
        {
            double result = getConsumption(1, 2000);
            Assert::AreEqual(7.0, result, 0.001);
        }

        TEST_METHOD(Consumption_Plane2_Weight3000_Returns6)
        {
            double result = getConsumption(2, 3000);
            Assert::AreEqual(6.0, result, 0.001);
        }

        // --- Негативные ---
        TEST_METHOD(Consumption_Plane1_Weight2001_Returns0)
        {
            double result = getConsumption(1, 2001);
            Assert::AreEqual(0.0, result, 0.001);
        }

        TEST_METHOD(Consumption_Plane2_Weight3001_Returns0)
        {
            double result = getConsumption(2, 3001);
            Assert::AreEqual(0.0, result, 0.001);
        }

        TEST_METHOD(Consumption_Plane3_Returns0)
        {
            double result = getConsumption(3, 500);
            Assert::AreEqual(0.0, result, 0.001);
        }
    };

    // ===== Тесты функции calcRefuel (сколько долить в точке B) =====
    TEST_CLASS(CalcRefuelTests)
    {
    public:
        TEST_METHOD_INITIALIZE(Setup)
        {
            Logger::WriteMessage(L"Запуск теста calcRefuel");
        }

        // --- Позитивные ---
        TEST_METHOD(Refuel_Plane2_AB300_BC400_Returns300)
        {
            // Arrange
            int plane = 2;
            double distAB = 300, distBC = 400, weight = 500;

            // Act
            double result = calcRefuel(plane, distAB, distBC, weight);

            // Assert
            Assert::AreEqual(300.0, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane1_AB100_BC250_Returns50)
        {
            double result = calcRefuel(1, 100, 250, 500);
            Assert::AreEqual(50.0, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane1_EnoughFuel_Returns0)
        {
            double result = calcRefuel(1, 100, 200, 500);
            Assert::AreEqual(0.0, result, 0.001);
        }

        // --- Граничные ---
        TEST_METHOD(Refuel_Plane1_ZeroDistances_Returns0)
        {
            double result = calcRefuel(1, 0, 0, 0);
            Assert::AreEqual(0.0, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane1_FullTankOnBothLegs_Returns300)
        {
            // 300 км по 1 л/км = ровно весь бак 300 л на каждом участке
            double result = calcRefuel(1, 300, 300, 500);
            Assert::AreEqual(300.0, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane2_AB_UsesBothTanksExactly_Returns200)
        {
            // 550 км * 2 л/км = 1100 л = 1000 основной + 100 временный
            double result = calcRefuel(2, 550, 100, 500);
            Assert::AreEqual(200.0, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane2_ExtraTankLeftover_Returns0)
        {
            // A->B тратит 40 л из временного бака, в нём остаётся 60 л.
            // B->C нужно 1060 л = 60 л из временного + 1000 л основного бака.
            double result = calcRefuel(2, 20, 530, 500);
            Assert::AreEqual(0.0, result, 0.001);
        }

        // --- Негативные ---
        TEST_METHOD(Refuel_Plane1_TooHeavy_ReturnsCannotLift)
        {
            double result = calcRefuel(1, 100, 100, 2500);
            Assert::AreEqual(CANNOT_LIFT, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane2_TooHeavy_ReturnsCannotLift)
        {
            double result = calcRefuel(2, 100, 100, 3001);
            Assert::AreEqual(CANNOT_LIFT, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane1_AB301_ReturnsCannotReachB)
        {
            double result = calcRefuel(1, 301, 0, 500);
            Assert::AreEqual(CANNOT_REACH_B, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane2_AB551_ReturnsCannotReachB)
        {
            double result = calcRefuel(2, 551, 0, 500);
            Assert::AreEqual(CANNOT_REACH_B, result, 0.001);
        }

        TEST_METHOD(Refuel_Plane1_BC301_ReturnsCannotReachC)
        {
            double result = calcRefuel(1, 100, 301, 500);
            Assert::AreEqual(CANNOT_REACH_C, result, 0.001);
        }
    };
}
