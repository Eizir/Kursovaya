#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../src/calculations.h"

int main(void)
{
    /* нормальные значения */
    assert(fabs(compute_q(73) - 51.05) < 1e-10);
    assert(fabs(compute_q(54) - 15.0) < 1e-10);
    assert(fabs(compute_q(90) - 80.0) < 1e-10);
    /* границы ветвей формулы и диапазона */
    assert(fabs(compute_q(55) - 76.25) < 1e-10);
    assert(fabs(compute_q(80) - 76.25) < 1e-10);
    assert(fabs(compute_q(95) - 90.0) < 1e-10);
    /* нарушение границ и область определения логарифма */
    assert(isnan(compute_q(20)) && isnan(compute_q(53)));
    assert(isnan(compute_q(96)) && isnan(compute_q(NAN)));
    /* контроль на границе LCL = 35 */
    assert(control(34.99) == STATE_LOW);
    assert(control(35.0) == STATE_NORMAL);
    assert(control(35.01) == STATE_NORMAL);
    assert(control(compute_q(54)) == STATE_LOW);
    assert(control(compute_q(73)) == STATE_NORMAL);
    puts("Все тесты пройдены.");
    return 0;
}
