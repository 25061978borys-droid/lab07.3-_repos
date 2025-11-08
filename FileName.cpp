// Lab_07_3.cpp
// Муравський Борис
// Лабораторна робота 16
// Опрацювання двовимірних масивів
// Завдання:
// 1. Впорядкувати рядки матриці за зростанням кількості однакових елементів у кожному рядку
// 2. Знайти номер першого стовпця, що не містить жодного від’ємного елемента
// 2025

#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** a, const int rowCount, const int colCount, const int Low, const int High);
void Print(int** a, const int rowCount, const int colCount);
int CountIdenticalElements(const int rowCount, const int colCount, int k = 0, int n = 1, int count = 0);
void Part1_SortRowsByIdenticalCount(int** a, const int rowCount, const int colCount, int k = 0, int n = 0);
void SwapRows(int* row1, int* row2, int colCount, int k = 0);
int Part2_FindFristNotNegativeColumn(int** a, const int rowCount, const int colCount, int k = 0, int n = 0, bool hasNegative = false);



int main() {
    srand((unsigned)time(NULL));

    int Low = -5;
    int High = 5;

    int rowCount, colCount;

    cout << "rowCount ";
    cin >> rowCount;

    cout << "colCount ";
    cin >> colCount;

    int** a = new int* [rowCount];
    for (int k = 0; k < rowCount; k++)
        a[k] = new int[colCount];

    Create(a, rowCount, colCount, Low, High);
    Print(a, rowCount, colCount);
    Part1_SortRowsByIdenticalCount(a, rowCount, colCount);
    Print(a, rowCount, colCount);
    int column = Part2_FindFristNotNegativeColumn(a, rowCount, colCount);
    if (column != -1)
        cout << "Column " << column << " contains the first non-negative element." << endl;
    else
        cout << "No non-negative elements found." << endl;


    for (int k = 0; k < rowCount; k++)
        delete[] a[k];
    delete[] a;

    return 0;
}
void Create(int** a, const int rowCount, const int colCount, const int Low, const int High) {
    for (int k = 0; k < rowCount; k++)
        for (int n = 0; n < colCount; n++)
            a[k][n] = Low + rand() % (High - Low + 1);
}
void Print(int** a, const int rowCount, const int colCount) {
    cout << endl;
    for (int k = 0; k < rowCount; k++) {
        for (int n = 0; n < colCount; n++)
            cout << setw(4) << a[k][n];
        cout << endl;
    }
}
void SwapRows(int* row1, int* row2, int colCount, int k)
{
    if (k == colCount)
        return;
    swap(row1[k], row2[k]);
    SwapRows(row1, row2, colCount, k + 1);
}

int CountIdenticalElements(const int rowCount, const int colCount, int k, int n, int count) {
    if (k > rowCount - 1)
        return count;
    if (n >= colCount)
        return CountIdenticalElements(rowCount, colCount, k + 1, 0, count);
    if (rowCount == colCount)
        count++;
    return CountIdenticalElements(rowCount, colCount, k, n + 1, count);
}


void Part1_SortRowsByIdenticalCount(int** a, const int rowCount, const int colCount, int k, int n) {
    if (k >= rowCount - 1)
        return;
    if (n >= colCount - k - 1)
    {
        Part1_SortRowsByIdenticalCount(a, rowCount, colCount, k + 1, 0);
        return;
    }

    if (CountIdenticalElements(rowCount, colCount, k, n) > CountIdenticalElements(rowCount, colCount, k, n + 1))
        SwapRows(a[k], a[k + 1], colCount);

    Part1_SortRowsByIdenticalCount(a, rowCount, colCount, k, n + 1);


}
int Part2_FindFristNotNegativeColumn(int** a, const int rowCount, const int colCount, int k, int n, bool hasNegative) {

    if (k >= rowCount)
        return -1;
    if (n >= colCount)
        return Part2_FindFristNotNegativeColumn(a, rowCount, colCount, k + 1, 0, false);
    if (a[k][n] >= 0)
        return n;
    hasNegative = true;
    return Part2_FindFristNotNegativeColumn(a, rowCount, colCount, k, n + 1, hasNegative);
}
