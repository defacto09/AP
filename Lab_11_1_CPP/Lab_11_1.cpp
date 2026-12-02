#include <iostream>
#include <fstream>
#include "text.h"

using namespace std;

int main()
{
    char fname[100];                     // ім'я файлу
    cout << "Ім'я файлу: ";
    cin >> fname;

    ifstream test(fname);                // перевірка, чи файл існує
    if (!test)
    {
        cout << "Файл не знайдено" << endl;
        return 1;
    }
    test.close();

    cout << "Вміст файлу:" << endl;
    PrintTXT(fname);

    int k = CountCommaDash(fname);
    if (k > 0)
        cout << "Пари \",-\" є, їх кількість: " << k << endl;
    else
        cout << "Пар \",-\" немає" << endl;

    return 0;
}
