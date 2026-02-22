#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_7_1it/lab_7_1it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab7
{
    TEST_CLASS(UnitTestLab7)
    {
    public:

        TEST_METHOD(TestCalc)
        {
            const int rowCount = 2;
            const int colCount = 4;

            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++)
                a[i] = new int[colCount];

            // Тестові дані
            a[0][0] = 10;
            a[0][1] = 16;
            a[0][2] = 12;
            a[0][3] = 7;

            a[1][0] = 18;
            a[1][1] = 24;
            a[1][2] = 20;
            a[1][3] = 5;

            int S = 0;
            int k = 0;

            Calc(a, rowCount, colCount, S, k);

            Assert::AreEqual(60, S);
            Assert::AreEqual(4, k);

            delete[] a[0];
            delete[] a[1];
            delete[] a;
        }

        TEST_METHOD(TestSort)
        {
            const int rowCount = 2;
            const int colCount = 4;

            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++)
                a[i] = new int[colCount];

            // Дані для сортування
            a[0][0] = 5; a[0][1] = 2; a[0][2] = 0; a[0][3] = 1;
            a[1][0] = 3; a[1][1] = 7; a[1][2] = 0; a[1][3] = 4;

            Sort(a, rowCount, colCount);

            // Після сортування перший стовпець має бути впорядкований
            Assert::AreEqual(3, a[0][0]);
            Assert::AreEqual(5, a[1][0]);

            delete[] a[0];
            delete[] a[1];
            delete[] a;
        }
    };
}