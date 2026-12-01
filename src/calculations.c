#include <math.h>
#include <stddef.h>
#include "calculations.h"

int validate_x(double x)
{
    return isfinite(x) && x > X_MIN;
}

int compute_q(double x, double *q)
{
    if (q == NULL || !validate_x(x))
        return -1;

    if (x < X_BOUND_1)
        *q = 4.0 * log(x - 53.0) + 15.0;
    else if (x <= X_BOUND_2)
        *q = ((x - 67.5) * (x - 67.5)) / 5.0 + 45.0;
    else
        *q = 2.0 * (x - 80.0) + 60.0;

    return 0;
}

State control(double q)
{
    if (q < Q_LOW)
        return STATE_LOW;
    if (q <= Q_HIGH)
        return STATE_NORMAL;
    return STATE_HIGH;
}

const char *state_name(State s)
{
    switch (s) {
    case STATE_LOW:    return "НИЗКИЙ";
    case STATE_NORMAL: return "НОРМА";
    case STATE_HIGH:   return "ВЫСОКИЙ";
    default:           return "НЕИЗВЕСТНО";
    }
}
