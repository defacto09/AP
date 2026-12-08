#include <iostream>
#include <iomanip>
#include <cstring>
#include "student.h"

const char* specStr[] = { "KN", "INF", "ME", "FI", "TN" };

int ReadInt(const char* prompt, const int min, const int max)
{
    int x;
    cout << prompt;
    while (!(cin >> x) || x < min || x > max)
    {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Помилка! Введіть число від " << min << " до " << max
             << ": ";
    }
    return x;
}

void Create(char* fname, const int N)
{
    ofstream f(fname, ios::binary);
    Student s;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cout << "  прізвище: ";
        cin >> s.prizv;
        s.kurs = ReadInt("  курс: ", 1, 6);
        s.spec = (Spec)ReadInt("  спеціальність (0 - KN, 1 - INF, "
                               "2 - ME, 3 - FI, 4 - TN): ", 0, 4);
        s.fizyka = ReadInt("  фізика: ", 1, 5);
        s.matematyka = ReadInt("  математика: ", 1, 5);
        switch (s.spec)
        {
        case KN:
            s.prohramuvannia = ReadInt("  програмування: ", 1, 5);
            break;
        case INF:
            s.chyselni_metody = ReadInt("  чисельні методи: ", 1, 5);
            break;
        default:
            s.pedahohika = ReadInt("  педагогіка: ", 1, 5);
            break;
        }
        f.write((char*)&s, sizeof(Student));
    }
}

void PrintHeader()
{
    cout << string(67, '=') << endl;
    cout << "| No | Surname    | Kurs | Spec "
         << "| Phys | Math | Prog | NumM | Ped |" << endl;
    cout << string(67, '-') << endl;
}

void PrintRow(const Student& s, const int no)
{
    cout << "| " << setw(2) << no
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

void Print(char* fname)
{
    ifstream f(fname, ios::binary);
    Student s;
    int i = 0;
    cout << "Список студентів" << endl;
    PrintHeader();
    while (f.read((char*)&s, sizeof(Student)))
        PrintRow(s, ++i);
    cout << string(67, '=') << endl;
}

int Count(char* fname)
{
    ifstream f(fname, ios::binary);
    f.seekg(0, ios::end);
    return f.tellg() / sizeof(Student);
}

Student fRead(fstream& f, const int i)
{
    Student s;
    f.seekg(i * (long)sizeof(Student));
    f.read((char*)&s, sizeof(Student));
    return s;
}

void fWrite(fstream& f, const int i, const Student& s)
{
    f.seekp(i * (long)sizeof(Student));
    f.write((char*)&s, sizeof(Student));
}

int iRead(fstream& g, const int i)
{
    int x;
    g.seekg(i * (long)sizeof(int));
    g.read((char*)&x, sizeof(int));
    return x;
}

void iWrite(fstream& g, const int i, const int x)
{
    g.seekp(i * (long)sizeof(int));
    g.write((char*)&x, sizeof(int));
}

bool Less(const Student& a, const Student& b)
{
    if (a.spec != b.spec)
        return a.spec < b.spec;
    if (a.matematyka != b.matematyka)
        return a.matematyka < b.matematyka;
    return strcmp(a.prizv, b.prizv) < 0;
}

void Sort(char* fname)
{
    int N = Count(fname);
    fstream f(fname, ios::binary | ios::in | ios::out);
    bool swapped = true;
    for (int i0 = 0; i0 < N - 1 && swapped; i0++)
    {
        swapped = false;
        Student a = fRead(f, 0);
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            Student b = fRead(f, i1 + 1);
            if (Less(b, a))
            {
                fWrite(f, i1, b);
                fWrite(f, i1 + 1, a);
                swapped = true;
            }
            else
                a = b;
        }
    }
}

void IndexSort(char* fname, char* iname)
{
    int N = Count(fname);
    fstream f(fname, ios::binary | ios::in);
    fstream g(iname, ios::binary | ios::in | ios::out | ios::trunc);
    for (int i = 0; i < N; i++)
        g.write((char*)&i, sizeof(int));
    bool swapped = true;
    for (int i0 = 0; i0 < N - 1 && swapped; i0++)
    {
        swapped = false;
        int a = iRead(g, 0);
        Student sa = fRead(f, a);
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            int b = iRead(g, i1 + 1);
            Student sb = fRead(f, b);
            if (Less(sb, sa))
            {
                iWrite(g, i1, b);
                iWrite(g, i1 + 1, a);
                swapped = true;
            }
            else
            {
                a = b;
                sa = sb;
            }
        }
    }
}

void PrintIndexSorted(char* fname, char* iname)
{
    fstream f(fname, ios::binary | ios::in);
    ifstream g(iname, ios::binary);
    int k, i = 0;
    cout << "Список студентів (індексне впорядкування)" << endl;
    PrintHeader();
    while (g.read((char*)&k, sizeof(int)))
        PrintRow(fRead(f, k), ++i);
    cout << string(67, '=') << endl;
}

int BinSearch(char* fname, const char* prizv, const Spec spec,
              const int matematyka)
{
    int N = Count(fname);
    fstream f(fname, ios::binary | ios::in);
    Student key, s;
    strcpy(key.prizv, prizv);
    key.spec = spec;
    key.matematyka = matematyka;
    int L = 0, R = N - 1, m;
    while (L <= R)
    {
        m = (L + R) / 2;
        s = fRead(f, m);
        if (strcmp(s.prizv, prizv) == 0 && s.spec == spec &&
            s.matematyka == matematyka)
            return m;
        if (Less(s, key))
            L = m + 1;
        else
            R = m - 1;
    }
    return -1;
}
