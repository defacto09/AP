#include <iostream>
#include "student.h"

int main()
{
    char fname[100], iname[100], prizv[20];
    cout << "Ім'я файлу даних: ";
    cin >> fname;
    int N = ReadInt("Кількість студентів N = ", 1, 100);
    Create(fname, N);

    bool sorted = false;
    int menuItem, spec, mat, found;
    do
    {
        cout << endl << "Виберіть дію:" << endl;
        cout << " [1] - вивід даних на екран" << endl;
        cout << " [2] - фізичне впорядкування" << endl;
        cout << " [3] - індексне впорядкування" << endl;
        cout << " [4] - бінарний пошук студента" << endl;
        cout << " [0] - вихід" << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 4);
        cout << endl;

        switch (menuItem)
        {
        case 1:
            Print(fname);
            break;
        case 2:
            Sort(fname);
            sorted = true;
            Print(fname);
            break;
        case 3:
            cout << "Ім'я індексного файлу: ";
            cin >> iname;
            IndexSort(fname, iname);
            PrintIndexSorted(fname, iname);
            break;
        case 4:
            if (!sorted)
                cout << "Спочатку впорядкуйте файл (пункт 2)" << endl;
            else
            {
                cout << "  прізвище: ";
                cin >> prizv;
                spec = ReadInt("  спеціальність (0 - KN, 1 - INF, "
                               "2 - ME, 3 - FI, 4 - TN): ", 0, 4);
                mat = ReadInt("  оцінка з математики: ", 1, 5);
                found = BinSearch(fname, prizv, (Spec)spec, mat);
                if (found != -1)
                    cout << "Студента знайдено, позиція " << found + 1
                         << endl;
                else
                    cout << "Такого студента немає" << endl;
            }
            break;
        }
    } while (menuItem != 0);

    return 0;
}
