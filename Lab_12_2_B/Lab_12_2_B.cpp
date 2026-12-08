#include <iostream>
#include "student.h"

using namespace std;

int main()
{
    char fname[100];
    cout << "Ім'я файлу: ";
    cin >> fname;

    Create(fname);
    Print(fname);

    cout << "Процент студентів, які вчаться на відмінно: "
         << PercentExcellent(fname) << "%" << endl;
    PrintPhysicsFive(fname);

    return 0;
}
