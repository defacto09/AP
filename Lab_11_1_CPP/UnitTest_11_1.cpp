#include <iostream>
#include <fstream>
#include <string>
#include "text.h"

using namespace std;

int passed = 0, failed = 0;

void Check(const string& name, bool ok)
{
    cout << (ok ? "[ PASSED ] " : "[ FAILED ] ") << name << endl;
    if (ok) passed++; else failed++;
}

void MakeFile(char* fname, const string& text)   // створити тестовий файл
{
    ofstream f(fname);
    f << text;
}

int main()
{
    char fname[] = "test.txt";

    MakeFile(fname, "a,-b\nc,-d,-e\n");
    Check("3 pairs in 2 lines", CountCommaDash(fname) == 3);

    MakeFile(fname, "a, -b\nc-,d\n");
    Check("no pairs (space, wrong order)", CountCommaDash(fname) == 0);

    MakeFile(fname, "a,\n-b\n");
    Check("comma and dash on different lines -> 0", CountCommaDash(fname) == 0);

    MakeFile(fname, "");
    Check("empty file -> 0", CountCommaDash(fname) == 0);

    MakeFile(fname, ",-,-,-");
    Check("no newline at end -> 3", CountCommaDash(fname) == 3);

    remove(fname);
    cout << endl << passed << " passed, " << failed << " failed" << endl;
    return failed;
}
