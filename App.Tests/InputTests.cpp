// InputTests.cpp - тесты модуля проверки ввода

#include "CppUnitTest.h"
#include "input.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace AppTests
{
    TEST_CLASS(InputTests)
    {
    public:
        // --- Позитивные ---
        TEST_METHOD(Input_Plane1_IsValid)
        {
            Assert::IsTrue(isValidPlane(1));
        }

        TEST_METHOD(Input_Plane2_IsValid)
        {
            Assert::IsTrue(isValidPlane(2));
        }

        TEST_METHOD(Input_Number100_IsValid)
        {
            Assert::IsTrue(isValidNumber(100));
        }

        // --- Граничные ---
        TEST_METHOD(Input_Number0_IsValid)
        {
            Assert::IsTrue(isValidNumber(0));
        }

        // --- Негативные ---
        TEST_METHOD(Input_Plane0_IsNotValid)
        {
            Assert::IsFalse(isValidPlane(0));
        }

        TEST_METHOD(Input_Plane3_IsNotValid)
        {
            Assert::IsFalse(isValidPlane(3));
        }

        TEST_METHOD(Input_NegativeNumber_IsNotValid)
        {
            Assert::IsFalse(isValidNumber(-1));
        }
    };
}
