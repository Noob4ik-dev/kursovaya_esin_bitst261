#include <stdio.h>
#include <locale.h>
#include <math.h>

int main() {
    setlocale(LC_ALL, "RU");
    double x, q, sum = 0, average, squares = 0;
    double values[40];
    int i;
    printf("Введите 40 значений расхода газа:\n");
    for (i = 0; i < 40; i++)
    {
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
                printf("Нельзя вычислить квадратный корень.\n");
                return 1;
            }
            q = 5 * sqrt(x - 49) + 5;
        }
        else if (x <= 120)
            q = 2 * (x - 85) + 50;
        else
            q = 4 * log(x - 118) + 60;

        values[i] = q;
        printf("Q = %.2f ", q);

        if (fabs(q - 50) > 1.5)
            printf("- отклонение\n");
        else
            printf("- норма\n");

        if (i < 9)
            sum += q;
    }

    average = sum / 9;

    for (i = 0; i < 9; i++)
        squares += (values[i] - average) * (values[i] - average);

    printf("Среднее значение: %.2f\n", average);
    printf("Среднее квадратичное отклонение: %.2f\n",
        sqrt(squares / 9));

    return 0;
}
