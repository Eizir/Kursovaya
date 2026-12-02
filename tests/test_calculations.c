#include <assert.h>
#include <math.h>
#include "../src/calculations.h"
int main(void) {
    double q;
    assert(compute_q(73, &q) == 0 && fabs(q-51.05)<1e-10);
    assert(compute_q(54, &q) == 0 && fabs(q-15)<1e-10);
    assert(compute_q(55, &q) == 0 && fabs(q-76.25)<1e-10);
    assert(compute_q(80, &q) == 0 && fabs(q-76.25)<1e-10);
    assert(compute_q(95, &q) == 0 && fabs(q-90)<1e-10);
    assert(compute_q(20, &q) != 0 && compute_q(53, &q) != 0);
    assert(compute_q(96, &q) != 0 && compute_q(NAN, &q) != 0);
    assert(control(34.99)==STATE_LOW && control(35)==STATE_NORMAL && control(35.01)==STATE_NORMAL);
    return 0;
}
