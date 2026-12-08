#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include "numbers.h"

using namespace std;

int passed = 0, failed = 0;

void Check(const string& name, bool ok)
{
    cout << (ok ? "[ PASSED ] " : "[ FAILED ] ") << name << endl;
    if (ok) passed++; else failed++;
}

void MakeFile(char* fname, int* a, const int n)
{
    ofstream f(fname, ios::binary);
    for (int i = 0; i < n; i++)
        f.write((char*)&a[i], sizeof(int));
}

int ReadAll(char* fname, int* a)
{
    ifstream f(fname, ios::binary);
    int n = 0;
    while (f.read((char*)&a[n], sizeof(int)))
        n++;
    return n;
}

int main()
{
    Check("IsCosValue(-1), (0), (1) -> true",
          IsCosValue(-1) && IsCosValue(0) && IsCosValue(1));
    Check("IsCosValue(2), (-2), (100) -> false",
          !IsCosValue(2) && !IsCosValue(-2) && !IsCosValue(100));

    char f[] = "test_f.dat", g[] = "test_g.dat";
    int a[] = { 5, -1, 0, 7, 1, -3 };
    MakeFile(f, a, 6);
    Check("CopyCosValues: 3 numbers copied", CopyCosValues(f, g) == 3);

    int b[10];
    int n = ReadAll(g, b);
    Check("result file = -1 0 1", n == 3 && b[0] == -1 && b[1] == 0 &&
          b[2] == 1);

    int c[] = { 2, 3, -5 };
    MakeFile(f, c, 3);
    Check("no suitable numbers -> 0", CopyCosValues(f, g) == 0 &&
          ReadAll(g, b) == 0);

    remove(f);
    remove(g);
    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return failed;
}
