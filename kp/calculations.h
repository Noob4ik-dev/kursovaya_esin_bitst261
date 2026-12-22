#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define _CRT_SECURE_NO_WARNINGS // чтобы Visual Studio не требовала scanf_s

#include <stdio.h>

#define N_MEAS 40    // сколько записей обрабатывается за один запуск
#define N_STAT 9     // по скольким первым значениям Q считается статистика
#define X_ODZ 49.0   // при X < 49 под корнем отрицательное число

// Настройки контроля измерений
typedef struct {
    double q0;        // базовое значение Q0
    double deviation; // допустимое отклонение dQ
    double x_min;     // минимальное допустимое X
    double x_max;     // максимальное допустимое X
} Settings;

// Возможные состояния процесса
typedef enum {
    NORMAL,
    DEVIATION
} ProcessState;

// Рассчитывает значение Q по заданному X
double calculate_q(double x);

// Определяет состояние процесса по отклонению Q от Q0
ProcessState check_state(double q, Settings settings);

// Запускает главное меню программы
int run_menu(char* fname);

// Открывает файл и передаёт поток на обработку
int process_file(const char* fname, Settings settings);

// Обрабатывает поток данных и считает статистику
int process_stream(FILE* fp, Settings settings, int stop_on_zero);

// Выводит X, Q и состояние процесса
void print_result(double x, double q, Settings settings);

#endif
