#include "complex.h"
#include <math.h>

complex_t complex_add(complex_t a, complex_t b) {
    complex_t result;

    result.re = a.re + b.re;
    result.im = a.im + b.im;

    return result;
}

complex_t complex_sub(complex_t a, complex_t b) {
    complex_t result;

    result.re = a.re - b.re;
    result.im = a.im - b.im;

    return result;
}

complex_t complex_mul(complex_t a, complex_t b) {
    complex_t result;

    result.re = a.re * b.re - a.im * b.im;
    result.im = a.re * b.im + a.im * b.re;

    return result;
}

complex_t complex_div(complex_t a, complex_t b) {
    complex_t result;

    double denom = b.re * b.re + b.im * b.im;
    result.re = (a.re * b.re + a.im * b.im) / denom;
    result.im = (a.im * b.re - a.re * b.im) / denom;

    return result;
}

complex_t complex_mul_scalar(complex_t a, double scalar) {
    complex_t result;

    result.re = a.re * scalar;
    result.im = a.im * scalar;

    return result;
}

double complex_modulus(complex_t z) {
    return sqrt(z.re * z.re + z.im * z.im);
}

double complex_arg(complex_t z) {
    return atan2(z.im, z.re);
}

complex_t complex_conj(complex_t z) {
    complex_t result;

    result.re = z.re;
    result.im = -z.im;

    return result;
}