#include <iostream>
#include <fstream>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <string>
#include "student.h"

using namespace std;

int passed = 0, failed = 0;

void Check(const string& name, bool ok)
{
    cout << (ok ? "[ PASSED ] " : "[ FAILED ] ") << name << endl;
    if (ok) passed++; else failed++;
}

Student Make(const char* prizv, Spec spec, int fizyka, int matematyka,
             int third)
{
    Student s;
    strcpy(s.prizv, prizv);
    s.kurs = 1;
    s.spec = spec;
    s.fizyka = fizyka;
    s.matematyka = matematyka;
    switch (spec)
    {
    case KN:
        s.prohramuvannia = third;
        break;
    case INF:
        s.chyselni_metody = third;
        break;
    default:
        s.pedahohika = third;
        break;
    }
    return s;
}

void MakeFile(char* fname, Student* p, const int n)
{
    ofstream f(fname, ios::binary);
    for (int i = 0; i < n; i++)
        f.write((char*)&p[i], sizeof(Student));
}

int main()
{
    Student p[4];
    p[0] = Make("Bondar", KN, 5, 5, 5);
    p[1] = Make("Koval", INF, 5, 4, 5);
    p[2] = Make("Melnyk", TN, 3, 5, 4);
    p[3] = Make("Shevchuk", ME, 5, 5, 5);

    Check("IsExcellent: ME 5 5 5 -> true", IsExcellent(p[3]));
    Check("IsExcellent: TN 3 5 4 -> false", !IsExcellent(p[2]));
    Check("IsExcellent: 5 5 5 -> true", IsExcellent(p[0]));
    Check("IsExcellent: 5 4 5 -> false", !IsExcellent(p[1]));

    char fname[] = "test.dat";
    MakeFile(fname, p, 4);
    Check("PercentExcellent(file) = 50%",
          fabs(PercentExcellent(fname) - 50) < 1e-9);
    p[3].pedahohika = 4;
    MakeFile(fname, p, 4);
    Check("After change = 25%", fabs(PercentExcellent(fname) - 25) < 1e-9);
    MakeFile(fname, p, 0);
    Check("Empty file = 0%", PercentExcellent(fname) == 0);

    remove(fname);
    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return failed;
}
