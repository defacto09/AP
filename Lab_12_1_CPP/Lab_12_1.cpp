#include <iostream>
#include "numbers.h"

using namespace std;

int main()
{
    char fname[100], gname[100];

    cout << "Ім'я першого файлу: ";
    cin >> fname;
    CreateBIN(fname);
    cout << "Вміст першого файлу: ";
    PrintBIN(fname);

    cout << "Ім'я другого файлу: ";
    cin >> gname;
    int k = CopyCosValues(fname, gname);
    cout << "Переписано чисел, які можуть бути значеннями cos x: " << k
         << endl;
    cout << "Вміст другого файлу: ";
    PrintBIN(gname);

    return 0;
}
