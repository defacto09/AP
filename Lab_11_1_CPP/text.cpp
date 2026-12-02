#include <iostream>
#include <fstream>
#include <string>
#include "text.h"

using namespace std;

void PrintTXT(char* fname)
{
    ifstream fin(fname);                 // відкрили файл для читання
    string s;                            // прочитаний рядок
    while (getline(fin, s))              // поки можна прочитати рядок
        cout << s << endl;
    cout << endl;
}

int CountCommaDash(char* fname)
{
    ifstream fin(fname);
    string s;
    int k = 0;                           // кількість пар ",-"
    while (getline(fin, s))
    {
        for (int j = 0; j + 1 < (int)s.length(); j++)   // j+1 - наступний символ
            if (s[j] == ',' && s[j + 1] == '-')
                k++;
    }
    return k;
}
