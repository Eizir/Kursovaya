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

int compute_q(double x, double *q)
{
    if (q == NULL || !validate_x(x))
        return -1;
    if (x < X_BOUND_1)
        *q = 4.0 * log(x - 53.0) + 15.0;
    else if (x <= X_BOUND_2)
        *q = (x - 67.5) * (x - 67.5) / 5.0 + 45.0;
    else
        *q = 2.0 * (x - 80.0) + 60.0;
    return 0;
}

State control(double q)
{
    return q < Q_LOW ? STATE_LOW : STATE_NORMAL;
}

const char *state_name(State s)
{
    return s == STATE_LOW ? "ТРЕВОГА" : "НОРМА";
}
