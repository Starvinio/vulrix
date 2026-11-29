#include "builtin.h"

// TODO: Allow for non-int exponents

double square(double base, double exponent_d) {
    double result = base;
    int exponent = (int)exponent_d;
    for (int i = 0; i < exponent-1; i++) result *= base;
    return result;
}
