#include <stdio.h>
#include <math.h>
#include <locale.h>

int main()
{
    setlocale(LC_ALL, "RU");

    double x, q;
    double sum = 0, average, deviation;
    double squares = 0;
    double values[40];
    int i;

    printf("Введите 40 измерений расхода газа:\n\n");

    for (i = 0; i < 40; i++)
    {
        printf("Измерение %d: ", i + 1);
        scanf_s("%lf", &x);

        if (x < 10 || x > 200)
        {
            printf("Ошибка! Введите число от 10 до 200.\n");
            return 1;
        }

        if (x < 50)
        {
            if (x < 49)
            {
                printf("Ошибка! Невозможно вычислить квадратный корень.\n");
                return 1;
            }

            q = 5 * sqrt(x - 49) + 5;
        }
        else if (x <= 120)
        {
            q = 2 * (x - 85) + 50;
        }
        else
        {
            q = 4 * log(x - 118) + 60;
        }

        values[i] = q;

        printf("Результат расчёта: %.2f\n", q);

        if (fabs(q - 50) > 1.5)
            printf("Состояние: отклонение!\n\n");
        else
            printf("Состояние: норма.\n\n");
    }

    for (i = 0; i < 9; i++)
    {
        sum += values[i];
    }

    average = sum / 9;

    for (i = 0; i < 9; i++)
    {
        squares += (values[i] - average) *
            (values[i] - average);
    }

    deviation = sqrt(squares / 9);

    printf("Статистика первых 9 измерений:\n");
    printf("Среднее значение: %.2f\n", average);
    printf("Среднее квадратичное отклонение: %.2f\n", deviation);

    return 0;
}