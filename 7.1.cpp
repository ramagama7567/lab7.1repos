#include <iostream>
#include <iomanip>
#include <time.h>

using namespace std;

void CreateRow(int** Q, const int rowNo, const int colCount,
    const int Low, const int High, int ColPot)
{
    Q[rowNo][ColPot] = Low + rand() % (High - Low + 1);

    if (ColPot < colCount - 1)
    {
        CreateRow(Q, rowNo, colCount, Low, High, ColPot + 1);
    }
}

void Create(int** Q, const int rowCount, const int colCount,
    const int Low, const int High, int rowNo)
{
    CreateRow(Q, rowNo, colCount, Low, High, 0);

    if (rowNo < rowCount - 1)
    {
        Create(Q, rowCount, colCount, Low, High, rowNo + 1);
    }
}

void MassivePrint(int** Q, const int rowNo, const int colCount, int colNo)
{
    cout << setw(5) << Q[rowNo][colNo];

    if (colNo < colCount - 1)
    {
        MassivePrint(Q, rowNo, colCount, colNo + 1);
    }
    else
    {
        cout << endl;
    }
}

void Print(int** Q, const int rowCount, const int colCount, int rowNo)
{
    MassivePrint(Q, rowNo, colCount, 0);

    if (rowNo < rowCount - 1)
    {
        Print(Q, rowCount, colCount, rowNo + 1);
    }
}

void Change(int** Q, const int rowCount, int col1, int col2, int rowNo)
{
    if (rowNo == rowCount)
    {
        return;
    }

    int tmp = Q[rowNo][col1];
    Q[rowNo][col1] = Q[rowNo][col2];
    Q[rowNo][col2] = tmp;

    Change(Q, rowCount, col1, col2, rowNo + 1);
}

void Sort(int** Q, const int rowCount, const int colCount, int i, int j)
{
    if (i >= colCount - 1)
    {
        return;
    }

    if (j < colCount - i - 1)
    {
        bool needSwap = false;

        if (Q[0][j] < Q[0][j + 1])
        {
            needSwap = true;
        }
        else if (Q[0][j] == Q[0][j + 1] && Q[1][j] > Q[1][j + 1])
        {
            needSwap = true;
        }
        else if (Q[0][j] == Q[0][j + 1] && Q[1][j] == Q[1][j + 1] && Q[2][j] > Q[2][j + 1])
        {
            needSwap = true;
        }

        if (needSwap)
        {
            Change(Q, rowCount, j, j + 1, 0);
        }

        Sort(Q, rowCount, colCount, i, j + 1);
    }
    else
    {
        Sort(Q, rowCount, colCount, i + 1, 0);
    }
}

void Sum(int** Q, const int rowNo, const int colCount, int& S, int& k, int colNo)
{
    
    int i_math = rowNo + 1;
    int j_math = colNo + 1;
    int sum_math = i_math + j_math;

    if ((Q[rowNo][colNo] % 2 == 0) && (sum_math % 8 != 0))
        
    {
        S += Q[rowNo][colNo];
        k++;
        Q[rowNo][colNo] = 0;
    }

    if (colNo < colCount - 1)
    {
        Sum(Q, rowNo, colCount, S, k, colNo + 1);
    }
}

void CalcSum(int** Q, const int rowCount, const int colCount, int& S, int& k, int rowNo)
{
    Sum(Q, rowNo, colCount, S, k, 0);

    if (rowNo < rowCount - 1)
    {
        CalcSum(Q, rowCount, colCount, S, k, rowNo + 1);
    }
}

int main()
{
    srand((unsigned)time(NULL));

    const int Low = 7;
    const int High = 62;
    const int rowCount = 7;
    const int colCount = 6;

    int** Q = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        Q[i] = new int[colCount];

    Create(Q, rowCount, colCount, Low, High, 0);

    cout << "Start (7x6):" << endl;
    cout << "--------------------------------" << endl;
    Print(Q, rowCount, colCount, 0);
    cout << "--------------------------------" << endl;

    Sort(Q, rowCount, colCount, 0, 0);

    cout << "Sorted (by columns <-, ->, ->):" << endl;
    cout << "--------------------------------" << endl;
    Print(Q, rowCount, colCount, 0);
    cout << "--------------------------------" << endl;

    int S = 0;
    int k = 0;
    CalcSum(Q, rowCount, colCount, S, k, 0);

    cout << "Results:" << endl;
    cout << "(S): " << S << endl;
    cout << "(k): " << k << endl;
    cout << endl;
    cout << "Final:" << endl;
    cout << "--------------------------------" << endl;
    Print(Q, rowCount, colCount, 0);
    cout << "--------------------------------" << endl;

    for (int i = 0; i < rowCount; i++)
        delete[] Q[i];
    delete[] Q;

    return 0;
}