#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

// Функція створення матриці випадковими числами
void Create(int** a, int rowCount, int colCount, int Low, int High);

// Функція виведення матриці
void Print(int** a, int rowCount, int colCount);

// Функція сортування рядків матриці
void Sort(int** a, int rowCount, int colCount);

// Функція перестановки двох рядків
void Change(int** a, int row1, int row2, int colCount);

// Функція обчислення суми і кількості за критерієм
void Calc(int** a, int rowCount, int colCount, int& S, int& k);

int main()
{
    srand((unsigned)time(NULL));

    int Low = 8;      // мінімальне значення елементів
    int High = 73;    // максимальне значення елементів

    int rowCount = 7; // кількість рядків
    int colCount = 6; // кількість стовпців

    // Динамічне створення матриці
    int** a = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        a[i] = new int[colCount];

    // Формування та виведення початкової матриці
    Create(a, rowCount, colCount, Low, High);

    cout << "Початкова матриця:" << endl;
    Print(a, rowCount, colCount);

    // Сортування матриці
    Sort(a, rowCount, colCount);

    cout << "Матриця після впорядкування:" << endl;
    Print(a, rowCount, colCount);

    // Обчислення за критерієм
    int S = 0; // сума елементів
    int k = 0; // кількість елементів

    Calc(a, rowCount, colCount, S, k);

    cout << "Сума елементів за критерієм = " << S << endl;
    cout << "Кількість елементів за критерієм = " << k << endl;

    cout << "Матриця після заміни елементів нулями:" << endl;
    Print(a, rowCount, colCount);

    // Очищення пам’яті
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];

    delete[] a;

    return 0;
}

// ---- Реалізація функцій ----

// Заповнення матриці випадковими числами
void Create(int** a, int rowCount, int colCount, int Low, int High)
{
    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
            a[i][j] = Low + rand() % (High - Low + 1);
}

// Виведення матриці у вигляді таблиці
void Print(int** a, int rowCount, int colCount)
{
    for (int i = 0; i < rowCount; i++)
    {
        for (int j = 0; j < colCount; j++)
            cout << setw(5) << a[i][j];
        cout << endl;
    }
    cout << endl;
}

// Сортування рядків за заданими ключами
void Sort(int** a, int rowCount, int colCount)
{
    for (int i0 = 0; i0 < rowCount - 1; i0++)
        for (int i1 = 0; i1 < rowCount - i0 - 1; i1++)
            if (
                // Перший ключ – 1 стовпець за зростанням
                (a[i1][0] > a[i1 + 1][0]) ||

                // Другий ключ – 2 стовпець за спаданням
                (a[i1][0] == a[i1 + 1][0] && a[i1][1] < a[i1 + 1][1]) ||

                // Третій ключ – 4 стовпець за спаданням
                (a[i1][0] == a[i1 + 1][0] &&
                    a[i1][1] == a[i1 + 1][1] &&
                    a[i1][3] < a[i1 + 1][3])
                )
            {
                Change(a, i1, i1 + 1, colCount);
            }
}

// Перестановка двох рядків місцями
void Change(int** a, int row1, int row2, int colCount)
{
    for (int j = 0; j < colCount; j++)
    {
        int tmp = a[row1][j];
        a[row1][j] = a[row2][j];
        a[row2][j] = tmp;
    }
}

// Обчислення кількості та суми елементів за критерієм
void Calc(int** a, int rowCount, int colCount, int& S, int& k)
{
    S = 0;
    k = 0;

    for (int i = 0; i < rowCount; i++)
        for (int j = 0; j < colCount; j++)
        {
            // ПРАВИЛЬНИЙ критерій:
            // Парні числа, які НЕ кратні 8
            if (a[i][j] % 2 == 0 && a[i][j] % 8 != 0)
            {
                S += a[i][j];
                k++;
                a[i][j] = 0; // заміна на нуль
            }
        }
}