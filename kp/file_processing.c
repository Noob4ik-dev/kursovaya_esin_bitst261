#include "calculations.h"
#include <math.h>

// Открывает файл с данными и передаёт его на обработку
int process_file(const char* fname, Settings settings)
{
    FILE* fp;
    int result;

    fp = fopen(fname, "rt");
    if (fp == NULL) {
        printf("\nФайл %s не удалось открыть\n", fname);
        return 1;
    }

    printf("\nОбработка файла %s\n", fname);
    result = process_stream(fp, settings, 0);
    fclose(fp);
    return result;
}

// Читает значения X по одному, считает Q, состояние и статистику по первым N_STAT значениям Q
int process_stream(FILE* fp, Settings settings, int stop_on_zero)
{
    double x, q;
    double sum = 0, sum_sq = 0;
    double mean, sko, disp;
    int records = 0;       // всего прочитано записей
    int count = 0;         // корректных измерений
    int invalid_count = 0; // некорректных записей
    int normal_count = 0;  // сколько раз была норма
    int stat_count = 0;    // сколько Q вошло в статистику
    int result, ch, valid_line;

    while (records < N_MEAS) {
        if (stop_on_zero)
            printf("X = ");

        result = fscanf(fp, "%lf", &x);
        if (result == EOF)
            break;

        if (result == 1 && stop_on_zero && x == 0)
            break;

        records++;

        // дочитываем строку до конца, лишние символы = ошибка записи
        valid_line = (result == 1);
        while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
            if (ch != ' ' && ch != '\t' && ch != '\r')
                valid_line = 0;
        }

        if (!valid_line) {
            printf("Запись %d: некорректная запись - пропуск\n", records);
            invalid_count++;
            continue;
        }

        if (x < settings.x_min || x > settings.x_max) {
            printf("Запись %d: X = %.2lf не лежит в диапазоне [%.2lf; %.2lf] - пропуск",
                records, x, settings.x_min, settings.x_max);
            if (x >= 10 && x < X_ODZ)
                printf(" (формула не определена, под корнем отрицательное число)");
            printf("\n");
            invalid_count++;
            continue;
        }

        q = calculate_q(x);
        printf("Запись %d: ", records);
        print_result(x, q, settings);
        count++;

        if (check_state(q, settings) == NORMAL)
            normal_count++;

        if (stat_count < N_STAT) {
            sum += q;
            sum_sq += q * q;
            stat_count++;
        }
    }

    if (ferror(fp)) {
        puts("\nОшибка при чтении потока данных!");
        return 1;
    }

    if (count == 0) {
        puts("\nПоток не содержит корректных данных!");
        return 0;
    }

    printf("\nВсего записей: %d\n", records);
    printf("Корректных измерений: %d\n", count);
    printf("Некорректных записей: %d\n", invalid_count);
    printf("Норма: %d, отклонение: %d\n", normal_count, count - normal_count);

    mean = sum / stat_count;
    disp = sum_sq / stat_count - mean * mean;
    if (disp < 0) // из-за погрешности округления может быть -0.0000001
        disp = 0;
    sko = sqrt(disp);

    if (stat_count < N_STAT)
        printf("\nВнимание: корректных значений меньше %d, статистика по %d значениям\n", N_STAT, stat_count);
    printf("\nРезультаты для Q[1..%d]:\n", stat_count);
    printf("Среднее значение: %.2lf\n", mean);
    printf("Среднеквадратическое отклонение: %.2lf\n", sko);

    return 0;
}
