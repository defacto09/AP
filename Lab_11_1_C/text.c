#include <stdio.h>
#include "text.h"

void PrintTXT(char* fname)
{
    FILE* f = fopen(fname, "r");         /* відкрили файл для читання */
    char s[256];                         /* прочитаний рядок */
    while (fgets(s, sizeof(s), f) != NULL)   /* поки можна прочитати рядок */
        printf("%s", s);                 /* fgets залишає '\n' у рядку */
    printf("\n");
    fclose(f);
}

int CountCommaDash(char* fname)
{
    FILE* f = fopen(fname, "r");
    char s[256];
    int k = 0;                           /* кількість пар ",-" */
    while (fgets(s, sizeof(s), f) != NULL)
    {
        for (int j = 0; s[j] != '\0' && s[j + 1] != '\0'; j++)
            if (s[j] == ',' && s[j + 1] == '-')
                k++;
    }
    fclose(f);
    return k;
}
