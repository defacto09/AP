#include <stdio.h>
#include "text.h"

int main()
{
    char fname[100];                     /* ім'я файлу */
    printf("Ім'я файлу: ");
    scanf("%99s", fname);

    FILE* test = fopen(fname, "r");      /* перевірка, чи файл існує */
    if (test == NULL)
    {
        printf("Файл не знайдено\n");
        return 1;
    }
    fclose(test);

    printf("Вміст файлу:\n");
    PrintTXT(fname);

    int k = CountCommaDash(fname);
    if (k > 0)
        printf("Пари \",-\" є, їх кількість: %d\n", k);
    else
        printf("Пар \",-\" немає\n");

    return 0;
}
