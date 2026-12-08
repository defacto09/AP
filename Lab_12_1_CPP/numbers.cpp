#include <iostream>
#include <fstream>
#include "numbers.h"

using namespace std;

void CreateBIN(char* fname)
{
    ofstream f(fname, ios::binary);
    int N, x;
    cout << "Кількість чисел N = ";
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        cout << "  x[" << i << "] = ";
        cin >> x;
        f.write((char*)&x, sizeof(x));
    }
}

void PrintBIN(char* fname)
{
    ifstream f(fname, ios::binary);
    int x;
    while (f.read((char*)&x, sizeof(x)))
        cout << x << " ";
    cout << endl;
}

bool IsCosValue(const int x)
{
    return x >= -1 && x <= 1;
}

int CopyCosValues(char* fname, char* gname)
{
    ifstream f(fname, ios::binary);
    ofstream g(gname, ios::binary);
    int x, k = 0;
    while (f.read((char*)&x, sizeof(x)))
        if (IsCosValue(x))
        {
            g.write((char*)&x, sizeof(x));
            k++;
        }
    return k;
}
