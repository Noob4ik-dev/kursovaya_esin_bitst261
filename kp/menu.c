#include "calculations.h"

// Очищает остаток строки после неправильного ввода
static void clear_input(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Главное меню и настройка параметров программы
int run_menu(char* fname)
{
    int choice, rc;
    double new_q0, new_deviation, new_x_min, new_x_max;
    Settings settings = { 50.0, 1.5, 49.0, 200.0 }; // dQ = 3% от Q0 = 50

    do {
        puts("\nАнализ расхода газа в реакторе (вариант 52)");
        puts("Выберите действие:\n"
             " 1 - ввод значений X с клавиатуры;\n"
             " 2 - расчёт по файлу data.txt (или последнему выбранному);\n"
             " 3 - ввести имя своего файла;\n"
             " 4 - настройка параметров контроля (Q0, dQ);\n"
             " 5 - настройка допустимого диапазона X;\n"
             " 6 - просмотр текущих настроек;\n"
             " 0 - выход.");
        printf("\nВаш выбор: ");

        rc = scanf("%d", &choice);
        if (rc == EOF) {
            puts("\nВвод закончился. Завершение программы.");
            return 0;
        }
        if (rc != 1) {
            puts("Ошибка: введите номер пункта меню.");
            clear_input();
            choice = -1;
            continue;
        }
        if (choice < 0 || choice > 6) {
            puts("Такого пункта нет в меню!");
            continue;
        }

        switch (choice) {
        case 0:
            puts("Завершение программы.");
            break;

        case 1:
            printf("\nВведите значения X (м3/ч) по одному, не больше %d.\n", N_MEAS);
            puts("Для завершения введите 0.");
            process_stream(stdin, settings, 1);
            puts("\nВвод завершён.");
            break;

        case 2:
            process_file(fname, settings);
            break;

        case 3:
            printf("Введите имя файла: ");
            if (scanf("%255s", fname) == 1)
                process_file(fname, settings);
            else
                puts("Ошибка ввода имени файла!");
            break;

        case 4:
            printf("\nТекущее базовое значение Q0: %.2lf", settings.q0);
            printf("\nВведите новое значение Q0: ");
            if (scanf("%lf", &new_q0) != 1) {
                puts("Ошибка: нужно ввести число!");
                clear_input();
                break;
            }
            printf("\nТекущий допуск dQ: %.2lf", settings.deviation);
            printf("\nВведите новый допуск dQ: ");
            if (scanf("%lf", &new_deviation) != 1 || new_deviation < 0) {
                puts("Ошибка: допуск должен быть неотрицательным числом!");
                clear_input();
                break;
            }
            settings.q0 = new_q0;
            settings.deviation = new_deviation;
            puts("\nПараметры контроля обновлены.");
            break;

        case 5:
            printf("\nТекущая минимальная граница X: %.2lf", settings.x_min);
            printf("\nВведите новую минимальную границу X: ");
            if (scanf("%lf", &new_x_min) != 1) {
                puts("Ошибка: нужно ввести число!");
                clear_input();
                break;
            }
            printf("\nТекущая максимальная граница X: %.2lf", settings.x_max);
            printf("\nВведите новую максимальную границу X: ");
            if (scanf("%lf", &new_x_max) != 1) {
                puts("Ошибка: нужно ввести число!");
                clear_input();
                break;
            }
            if (new_x_min < X_ODZ || new_x_max <= new_x_min) {
                printf("Ошибка: минимальная граница должна быть не меньше %.0f, а максимальная - больше минимальной.\n", X_ODZ);
                break;
            }
            settings.x_min = new_x_min;
            settings.x_max = new_x_max;
            puts("\nДопустимый диапазон X обновлён.");
            break;

        case 6:
            puts("\nТекущие настройки программы:");
            printf("Базовое значение Q0: %.2lf\n", settings.q0);
            printf("Допустимое отклонение dQ: %.2lf\n", settings.deviation);
            printf("Минимальное значение X: %.2lf\n", settings.x_min);
            printf("Максимальное значение X: %.2lf\n", settings.x_max);
            break;
        }
    } while (choice != 0);

    return 0;
}

// Выводит X, Q и состояние процесса
void print_result(double x, double q, Settings settings)
{
    if (check_state(q, settings) == NORMAL)
        printf("X: %.2lf, Q: %.2lf, НОРМА\n", x, q);
    else
        printf("X: %.2lf, Q: %.2lf, ОТКЛОНЕНИЕ\n", x, q);
}
