#include <stdio.h>
#include "text.h"

int passed = 0, failed = 0;

void Check(const char* name, int ok)
{
    printf("%s %s\n", ok ? "[ PASSED ]" : "[ FAILED ]", name);
    if (ok) passed++; else failed++;
}

void MakeFile(char* fname, const char* text)   /* створити тестовий файл */
{
    FILE* f = fopen(fname, "w");
    fputs(text, f);
    fclose(f);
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
    printf("\n%d passed, %d failed\n", passed, failed);
    return failed;
}
