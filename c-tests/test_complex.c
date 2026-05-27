#include "complex.h"
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define EPS 1e-9
#define TOTAL_TESTS 25

void assert_complex(complex_t actual,
                    complex_t expected,
                    const char* msg,
                    size_t *passed_count) {
    if (fabs(actual.re - expected.re) < EPS && fabs(actual.im - expected.im) < EPS) {
        printf("\tPASSED: %s\n", msg);
        (*passed_count)++;
    }
    else
        printf("\tFAILED: %s (got %.2f%+.2fi, expected %.2f%+.2fi)\n",
               msg, actual.re, actual.im, expected.re, expected.im);
}

void assert_double(double actual,
                   double expected,
                   const char* msg,
                   size_t *passed_count) {
    if (fabs(actual - expected) < EPS) {
        printf("\tPASSED: %s\n", msg);
        (*passed_count)++;
    }
    else
        printf("\tFAILED: %s (got %.4f, expected %.4f)\n",
               msg, actual, expected);
}

void assert_nan_or_inf(complex_t actual,
                       const char* msg,
                       size_t *passed_count) {
    if (isnan(actual.re) || isinf(actual.re)
        || isnan(actual.im) || isinf(actual.im)) {
        printf("\tPASSED: %s\n", msg);
        (*passed_count)++;
    }
    else
        printf("FAILED: %s (got %.2f%+.2fi, expected NaN/Inf)\n",
               msg, actual.re, actual.im);
}

int main(void) {
    complex_t a = { 3.0, 4.0 };
    complex_t b = { 1.0, 2.0 };
    complex_t zero = { 0.0, 0.0 };
    complex_t one = { 1.0, 0.0 };
    size_t tests_passed = 0;

    printf("\n=== C Tests for Complex Library ===\n\n");

    assert_complex(complex_add(a, b), (complex_t) { 4.0, 6.0 },
                   "3+4i + 1+2i = 4+6i", &tests_passed);
    assert_complex(complex_add(a, zero), a,
                   "3+4i + 0 = 3+4i", &tests_passed);

    assert_complex(complex_sub(a, b), (complex_t) { 2.0, 2.0 },
                   "3+4i - 1+2i = 2+2i", &tests_passed);
    assert_complex(complex_sub(a, zero), a,
                   "3+4i - 0 = 3+4i", &tests_passed);
    assert_complex(complex_sub(zero, a), (complex_t) { -3.0, -4.0 },
                   "0 - 3+4i = -3-4i", &tests_passed);

    assert_complex(complex_mul(a, b), (complex_t) { -5.0, 10.0 },
                   "(3+4i)*(1+2i) = -5+10i", &tests_passed);
    assert_complex(complex_mul(a, zero), zero,
                   "(3+4i)*0 = 0", &tests_passed);
    assert_complex(complex_mul(a, one), a,
                   "(3+4i)*1 = 3+4i", &tests_passed);

    assert_complex(complex_div(a, b), (complex_t) { 2.2, -0.4 },
                   "(3+4i)/(1+2i) = 2.2-0.4i", &tests_passed);
    assert_complex(complex_div(a, one), a,
                   "(3+4i)/1 = 3+4i", &tests_passed);
    assert_nan_or_inf(complex_div(a, zero),
                      "(3+4i)/0 = NaN/Inf", &tests_passed);

    assert_complex(complex_mul_scalar(a, 2.0), (complex_t) { 6.0, 8.0 },
                   "(3+4i)*2 = 6+8i", &tests_passed);
    assert_complex(complex_mul_scalar(a, 0.0), zero,
                   "(3+4i)*0 = 0", &tests_passed);
    assert_complex(complex_mul_scalar(a, -1.0), (complex_t) { -3.0, -4.0 },
                   "(3+4i)*(-1) = -3-4i", &tests_passed);

    assert_double(complex_modulus(a), 5.0,
                  "|3+4i| = 5", &tests_passed);
    assert_double(complex_modulus(zero), 0.0,
                  "|0| = 0", &tests_passed);
    assert_double(complex_modulus((complex_t) { -3.0, -4.0 }), 5.0,
                  "|-3-4i| = 5", &tests_passed);

    assert_double(complex_arg((complex_t) { 1.0, 1.0 }), M_PI / 4,
                  "arg(1+i) = π/4", &tests_passed);
    assert_double(complex_arg((complex_t) { 1.0, 0.0 }), 0.0,
                  "arg(1) = 0", &tests_passed);
    assert_double(complex_arg((complex_t) { 0.0, 1.0 }), M_PI / 2,
                  "arg(i) = π/2", &tests_passed);
    assert_double(complex_arg((complex_t) { -1.0, 0.0 }), M_PI,
                  "arg(-1) = π", &tests_passed);
    assert_double(complex_arg(zero), 0.0,
                  "arg(0) = 0", &tests_passed);

    assert_complex(complex_conj(a), (complex_t) { 3.0, -4.0 },
                   "conj(3+4i) = 3-4i", &tests_passed);
    assert_complex(complex_conj((complex_t) { -3.0, -4.0 }), (complex_t) { -3.0, 4.0 },
                   "conj(-3-4i) = -3+4i", &tests_passed);
    assert_complex(complex_conj(one), one,
                   "conj(5) = 5", &tests_passed);

    printf("\n=== RESULTS: %zu/%d tests passed ===\n\n", tests_passed, TOTAL_TESTS);

    return tests_passed == TOTAL_TESTS ? 0 : 1;
}