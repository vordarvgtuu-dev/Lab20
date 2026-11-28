#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_LINE 256




void task1_average_from_file(void) {
    printf("ЗАДАНИЕ 1: Вычисление среднего арифметического чисел из файла temp.txt\n");

    FILE* in = fopen("temp.txt", "r");
    if (in == NULL) {

        printf("Файл temp.txt не найден. Создаю тестовый temp.txt с числами 10 20 30 40 50...\n");
        FILE* create = fopen("temp.txt", "w");
        if (create != NULL) {
            fprintf(create, "10\n20\n30\n40\n50\n");
            fclose(create);
        }
        in = fopen("temp.txt", "r");
        if (in == NULL) return;
    }

    double a, sum = 0.0;
    int n = 0;


    while (!feof(in)) {
        if (fscanf(in, "%lf", &a) == 1) {
            sum += a;
            n++;
        }
        else {
            fgetc(in); 
        }
    }

    fclose(in);


    if (n > 0) {
        printf("Прочитано чисел: %d | Сумма: %.2lf | Среднее арифметическое: %.4lf\n", n, sum, sum / n);
    }
    else {
        printf("В файле temp.txt не найдено чисел.\n");
    }
}


void make_output_filename(const char* src, char* dst, const char* suffix) {
    const char* dot = strrchr(src, '.');
    if (dot != NULL) {
        int base_len = (int)(dot - src);
        strncpy(dst, src, base_len);
        dst[base_len] = '\0';
        strcat(dst, suffix);
        strcat(dst, dot);
    }
    else {
        strcpy(dst, src);
        strcat(dst, suffix);
    }
}


void task2_neighbor_average(void) {
    printf("\nЗАДАНИЕ 2 (Вариант 6): Среднее арифметическое двух соседних чисел\n");


    FILE* sample = fopen("input.dat", "w");
    if (sample != NULL) {
        fprintf(sample, "12.5\n4.5\n10.0\n20.0\n7.2\n");
        fclose(sample);
    }


    char in_name;
    char out_name;

    printf("Введите имя входного файла (например, input.dat): ");
    scanf("%99s", in_name);

    FILE* in = fopen(in_name, "r");
    if (in == NULL) {
        printf("Ошибка: не удалось открыть файл %s!\n", in_name);
        return;
    }

    make_output_filename(in_name, out_name, "_avg");

    FILE* out = fopen(out_name, "w");
    if (out == NULL) {
        printf("Ошибка создания выходного файла %s!\n", out_name);
        fclose(in);
        return;
    }

    double prev, curr;
    int pairs_count = 0;


    if (fscanf(in, "%lf", &prev) == 1) {

        while (fscanf(in, "%lf", &curr) == 1) {
            double avg = (prev + curr) / 2.0;
            fprintf(out, "%.2lf\n", avg);
            prev = curr; 
            pairs_count++;
        }
    }

    fclose(in);
    fclose(out);

    printf("Обработано соседних пар: %d. Результат записан в файл: %s\n", pairs_count, out_name);
}


void task3_winter_exclamation(void) {
    printf("\nЗАДАНИЕ 3 (Вариант 6): Добавление '!' перед началом каждой строки файла winter.txt\n");


    FILE* create = fopen("winter.txt", "w");
    if (create != NULL) {
        fprintf(create, "Winter1, winter2.\n");
        fprintf(create, "Let's go skate.\n");
        fprintf(create, "Winter3, winter4.\n");
        fprintf(create, "Don't be late.\n");
        fprintf(create, "Winter5, winter6.\n");
        fprintf(create, "Let's go roll.\n");
        fprintf(create, "Winter_7, winter_8.\n");
        fprintf(create, "In the snow.\n");
        fprintf(create, "Winter, Winter!\n");
        fprintf(create, "Winter, Winter!\n");
        fclose(create);

    }

    FILE* in = fopen("winter.txt", "r");
    FILE* out = fopen("winter_result.txt", "w");
    if (in == NULL || out == NULL) {
        printf("Ошибка открытия файла winter.txt!\n");
        if (in) fclose(in);
        if (out) fclose(out);
        return;
    }

    char line[MAX_LINE];
    printf("\nРезультат обработки строк:\n");
    while (fgets(line, MAX_LINE, in) != NULL) {
        printf("!%s", line);
        fprintf(out, "!%s", line);
    }
    printf("\nРезультат также сохранен в файл winter_result.txt.\n");

    fclose(in);
    fclose(out);
}



int main(void) {
    setlocale(LC_ALL, "Russian");

    task1_average_from_file();
    task2_neighbor_average();
    task3_winter_exclamation();

    return 0;

}
