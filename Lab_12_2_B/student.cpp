#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "student.h"

using namespace std;

const char* specStr[] = { "KN", "INF", "ME", "FI", "TN" };

void Create(char* fname)
{
    ofstream f(fname, ios::binary);
    Student s;
    int N, spec;
    cout << "Кількість студентів N = ";
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cout << "  прізвище: ";
        cin >> s.prizv;
        cout << "  курс: ";
        cin >> s.kurs;
        cout << "  спеціальність (0 - KN, 1 - INF, 2 - ME, 3 - FI, 4 - TN): ";
        cin >> spec;
        s.spec = (Spec)spec;
        cout << "  фізика: ";
        cin >> s.fizyka;
        cout << "  математика: ";
        cin >> s.matematyka;
        switch (s.spec)
        {
        case KN:
            cout << "  програмування: ";
            cin >> s.prohramuvannia;
            break;
        case INF:
            cout << "  чисельні методи: ";
            cin >> s.chyselni_metody;
            break;
        default:
            cout << "  педагогіка: ";
            cin >> s.pedahohika;
            break;
        }
        f.write((char*)&s, sizeof(Student));
    }
}

void Print(char* fname)
{
    ifstream f(fname, ios::binary);
    Student s;
    int i = 0;
    cout << "Список студентів" << endl;
    cout << string(67, '=') << endl;
    cout << "| No | Surname    | Kurs | Spec "
         << "| Phys | Math | Prog | NumM | Ped |" << endl;
    cout << string(67, '-') << endl;
    while (f.read((char*)&s, sizeof(Student)))
    {
        i++;
        cout << "| " << setw(2) << i
             << " | " << setw(10) << left << s.prizv << right
             << " | " << setw(4) << s.kurs
             << " | " << setw(4) << specStr[s.spec]
             << " | " << setw(4) << s.fizyka
             << " | " << setw(4) << s.matematyka << " | ";
        switch (s.spec)
        {
        case KN:
            cout << setw(4) << s.prohramuvannia << " |      |     |";
            break;
        case INF:
            cout << "     | " << setw(4) << s.chyselni_metody << " |     |";
            break;
        default:
            cout << "     |      | " << setw(3) << s.pedahohika << " |";
            break;
        }
        cout << endl;
    }
    cout << string(67, '=') << endl;
}

bool IsExcellent(const Student& s)
{
    return s.fizyka == 5 && s.matematyka == 5 && s.prohramuvannia == 5;
}

double PercentExcellent(char* fname)
{
    ifstream f(fname, ios::binary);
    Student s;
    int n = 0, k = 0;
    while (f.read((char*)&s, sizeof(Student)))
    {
        n++;
        if (IsExcellent(s))
            k++;
    }
    if (n == 0)
        return 0;
    return 100.0 * k / n;
}

void PrintPhysicsFive(char* fname)
{
    ifstream f(fname, ios::binary);
    Student s;
    cout << "Студенти з оцінкою 5 з фізики:" << endl;
    while (f.read((char*)&s, sizeof(Student)))
        if (s.fizyka == 5)
            cout << "  " << s.prizv << endl;
}
