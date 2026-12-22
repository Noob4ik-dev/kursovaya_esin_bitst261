#include "calculations.h"
#include <math.h>

// Вычисляет показатель Q по расходу газа X (кусочная функция варианта 52)
double calculate_q(double x)
{
    if (x >= X_ODZ && x < 50)
        return 5 * sqrt(x - 50 + 1) + 5;
    if (x >= 50 && x <= 120)
        return 2 * (x - 85) + 50;
    if (x > 120)
        return 4 * log(x - 120 + 2) + 60;

    return NAN; // при X < 49 формула не определена
}

// Норма, если Q отличается от Q0 не больше чем на dQ
ProcessState check_state(double q, Settings settings)
{
    double dif = fabs(q - settings.q0);

    if (dif <= settings.deviation)
        return NORMAL;
    return DEVIATION;
}
