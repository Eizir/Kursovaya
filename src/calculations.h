#ifndef CALCULATIONS_H
#define CALCULATIONS_H

#define X_MIN       53.0
#define X_BOUND_1   55.0
#define X_BOUND_2   80.0

#define Q_LOW       30.0
#define Q_HIGH      70.0

typedef enum {
    STATE_LOW = 0,
    STATE_NORMAL = 1,
    STATE_HIGH = 2
} State;

/* Проверка допустимости X: X > 53 */
int validate_x(double x);

/* Вычисление Q = f(X) по кусочной формуле варианта */
int compute_q(double x, double *q);

/* Определение состояния по порогам Q */
State control(double q);

/* Текстовое название состояния */
const char *state_name(State s);

#endif
