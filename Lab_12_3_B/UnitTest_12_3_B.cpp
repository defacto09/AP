#include <iostream>
#include <cstdio>
#include <cstring>
#include "student.h"

int passed = 0, failed = 0;

void Check(const string& name, bool ok)
{
    cout << (ok ? "[ PASSED ] " : "[ FAILED ] ") << name << endl;
    if (ok) passed++; else failed++;
}

Student Make(const char* prizv, Spec spec, int matematyka)
{
    Student s;
    strcpy(s.prizv, prizv);
    s.kurs = 1;
    s.spec = spec;
    s.fizyka = 5;
    s.matematyka = matematyka;
    s.pedahohika = 5;
    return s;
}

bool Is(fstream& f, const int i, const char* prizv)
{
    return strcmp(fRead(f, i).prizv, prizv) == 0;
}

int main()
{
    Student p[5];
    p[0] = Make("Shevchuk", INF, 4);
    p[1] = Make("Bondar", KN, 5);
    p[2] = Make("Koval", INF, 4);
    p[3] = Make("Melnyk", KN, 3);
    p[4] = Make("Tkachuk", TN, 5);

    Check("Less: KN before INF", Less(p[1], p[2]));
    Check("Less: same spec, math 3 before 5", Less(p[3], p[1]));
    Check("Less: same spec and math, Koval before Shevchuk",
          Less(p[2], p[0]) && !Less(p[0], p[2]));

    char fname[] = "test.dat", iname[] = "test.idx";
    {
        ofstream f(fname, ios::binary);
        for (int i = 0; i < 5; i++)
            f.write((char*)&p[i], sizeof(Student));
    }
    Check("Count = 5", Count(fname) == 5);

    IndexSort(fname, iname);
    {
        fstream g(iname, ios::binary | ios::in);
        Check("IndexSort: index file = 3 1 2 0 4",
              iRead(g, 0) == 3 && iRead(g, 1) == 1 && iRead(g, 2) == 2 &&
              iRead(g, 3) == 0 && iRead(g, 4) == 4);
        fstream f(fname, ios::binary | ios::in);
        Check("IndexSort: data file not changed", Is(f, 0, "Shevchuk"));
    }

    Sort(fname);
    {
        fstream f(fname, ios::binary | ios::in);
        Check("Sort: Melnyk Bondar Koval Shevchuk Tkachuk",
              Is(f, 0, "Melnyk") && Is(f, 1, "Bondar") && Is(f, 2, "Koval") &&
              Is(f, 3, "Shevchuk") && Is(f, 4, "Tkachuk"));
    }

    Check("BinSearch: Koval INF 4 -> 2",
          BinSearch(fname, "Koval", INF, 4) == 2);
    Check("BinSearch: Koval INF 5 -> -1",
          BinSearch(fname, "Koval", INF, 5) == -1);
    Check("BinSearch: Petrenko KN 5 -> -1",
          BinSearch(fname, "Petrenko", KN, 5) == -1);

    remove(fname);
    remove(iname);
    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return failed;
}
