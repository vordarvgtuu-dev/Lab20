#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>


void task1(void) {
    printf("ЗАДАНИЕ 1: Среднее арифметическое чисел из temp.txt\n");

    FILE* in = fopen("temp.txt", "r");
    if (in == NULL) {
        printf("Ошибка: файл temp.txt не найден в папке с программой.\n");
        return;
    }

    int a;
    int sum = 0;
    int n = 0;


    while (fscanf(in, "%d", &a) == 1) {
        sum += a;
        n++;
    }
    fclose(in);

    if (n > 0) {
        printf("Количество чисел: %d, сумма: %d, среднее: %.2f\n", n, sum, (float)sum / n);
    } else {
        printf("В файле temp.txt нет целых чисел.\n");
    }
}


void task2(void) {
    printf("\nЗАДАНИЕ 2 (Вариант 6): Среднее двух соседних чисел\n");

    char in_name[100];
    char out_name[100];

    printf("Введите имя входного файла (например, input.dat): ");
    scanf("%99s", in_name);

    FILE* in = fopen(in_name, "r");
    if (in == NULL) {
        printf("Ошибка: файл %s не найден.\n", in_name);
        return;
    }


    strcpy(out_name, in_name);
    char* dot = strrchr(out_name, '.');
    if (dot != NULL) {
        char ext[20];
        strcpy(ext, dot);      
        strcpy(dot, "_avg");   
        strcat(out_name, ext); 
    } else {
        strcat(out_name, "_avg");
    }

    FILE* out = fopen(out_name, "w");
    if (out == NULL) {
        printf("Ошибка создания файла %s.\n", out_name);
        fclose(in);
        return;
    }

    double prev, curr;

    if (fscanf(in, "%lf", &prev) == 1) {
        while (fscanf(in, "%lf", &curr) == 1) {
            fprintf(out, "%.2lf\n", (prev + curr) / 2.0);
            prev = curr;
        }
    }

    fclose(in);
    fclose(out);
    printf("Готово! Результат сохранен в файл %s\n", out_name);
}


void task3(void) {
    printf("\nЗАДАНИЕ 3 (Вариант 6): Символ '!' в начале строк winter.txt\n");

    FILE* in = fopen("winter.txt", "r");
    if (in == NULL) {
        printf("Ошибка: файл winter.txt не найден в папке с программой.\n");
        return;
    }

    char line[256];
    while (fgets(line, 256, in) != NULL) {
        printf("!%s", line);
    }
    printf("\n");

    fclose(in);
}

int main(void) {
    setlocale(LC_ALL, "Russian");

    task1();
    task2();
    task3();

    return 0;
}
