#define _CRT_SECURE_NO_DEPRECATE

#include <stdio.h>
#include <locale.h>
#include <math.h>

int main()
{
    setlocale(LC_ALL, "RU");

    double x, q;
    double values[40];
    double sum = 0, average, squares = 0, sko;
    int i;

    printf("Введите 40 значений расхода газа (от 10 до 200 м3/ч):\n");

    for (i = 0; i < 40; i++)
    {
        printf("X[%d] = ", i + 1);
        scanf("%lf", &x);

        if (x < 10 || x > 200)
        {
            printf("Ошибка! Значение должно быть от 10 до 200. Попробуйте снова.\n");
            i--;
            continue;
        }

        if (x < 50)
        {
            if (x < 49)
            {
                printf("Ошибка ОДЗ: под корнем отрицательное число. Введите другое значение.\n");
                i--;
                continue;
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
        printf("Q = %.2f ", q);

        if (fabs(q - 50) > 1.5)
            printf("- отклонение\n");
        else
            printf("- норма\n");

        if (i < 9)
            sum += q;
    }

    average = sum / 9.0;

    for (i = 0; i < 9; i++)
    {
        squares += (values[i] - average) * (values[i] - average);
    }

    sko = sqrt(squares / 9.0);

    printf("\nРезультаты для Q[1..9]:\n");
    printf("Среднее значение: %.2f\n", average);
    printf("Среднеквадратическое отклонение: %.2f\n", sko);

    return 0;
}
