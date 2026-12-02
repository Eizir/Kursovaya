#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define X_MIN 20.0
#define X_MAX 95.0
#define X_LOG_LIMIT 53.0
#define X_BOUND_1 55.0
#define X_BOUND_2 80.0
#define Q_LOW 35.0

typedef enum { STATE_LOW = 0, STATE_NORMAL = 1 } State;

int validate_x(double x);
const char *x_error(double x);
int compute_q(double x, double *q);
State control(double q);
const char *state_name(State s);
#endif
