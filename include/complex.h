#ifndef COMPLEX_H
#define COMPLEX_H

typedef struct {
    double re;
    double im;
} complex_t;

complex_t complex_add(complex_t a, complex_t b);
complex_t complex_sub(complex_t a, complex_t b);
complex_t complex_mul(complex_t a, complex_t b);
complex_t complex_div(complex_t a, complex_t b);
complex_t complex_mul_scalar(complex_t a, double scalar);

double complex_modulus(complex_t z);
double complex_arg(complex_t z);
complex_t complex_conj(complex_t z);

#endif