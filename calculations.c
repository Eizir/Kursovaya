#include <math.h>
#include <stddef.h>
#include "calculations.h"

const char *x_error(double x)
{
    if (!isfinite(x) || x < X_MIN || x > X_MAX)
        return "X вне диапазона 20..95 % или не является конечным числом";
    if (x <= X_LOG_LIMIT)
        return "логарифм не определён: необходимо X > 53";
    return NULL;
}

int validate_x(double x)
{
    return x_error(x) == NULL;
}

double compute_q(double x)
{
    if (!validate_x(x))
        return NAN;
    if (x < X_BOUND_1)
        return 4.0 * log(x - X_LOG_LIMIT) + 15.0;
    if (x <= X_BOUND_2)
        return (x - 67.5) * (x - 67.5) / 5.0 + 45.0;
    return 2.0 * (x - 80.0) + 60.0;
}

State control(double q)
{
    return q < Q_LOW ? STATE_LOW : STATE_NORMAL;
}

const char *state_name(State s)
{
    return s == STATE_LOW ? "ТРЕВОГА" : "НОРМА";
}
