import ctypes
import math
import sys

lib = ctypes.CDLL("./build/libcomplex.so")

class Complex(ctypes.Structure):
    _fields_ = [("re", ctypes.c_double), ("im", ctypes.c_double)]
    
    def __repr__(self):
        sign = "+" if self.im >= 0 else "-"
        return f"{self.re}{sign}{abs(self.im)}i"

lib.complex_add.argtypes = [Complex, Complex]
lib.complex_add.restype = Complex
lib.complex_sub.argtypes = [Complex, Complex]
lib.complex_sub.restype = Complex
lib.complex_mul.argtypes = [Complex, Complex]
lib.complex_mul.restype = Complex
lib.complex_div.argtypes = [Complex, Complex]
lib.complex_div.restype = Complex
lib.complex_mul_scalar.argtypes = [Complex, ctypes.c_double]
lib.complex_mul_scalar.restype = Complex
lib.complex_modulus.argtypes = [Complex]
lib.complex_modulus.restype = ctypes.c_double
lib.complex_arg.argtypes = [Complex]
lib.complex_arg.restype = ctypes.c_double
lib.complex_conj.argtypes = [Complex]
lib.complex_conj.restype = Complex

EPS = 1e-9
TOTAL_TESTS = 25
tests_passed = 0

def assert_complex(actual, expected, msg):
    global tests_passed
    if abs(actual.re - expected.re) < EPS and abs(actual.im - expected.im) < EPS:
        print(f"\tPASSED: {msg}")
        tests_passed += 1
    else:
        print(f"\tFAILED: {msg} (got {actual.re:.2f}{actual.im:+.2f}i, "
              f"expected {expected.re:.2f}{expected.im:+.2f}i)")

def assert_double(actual, expected, msg):
    global tests_passed
    if abs(actual - expected) < EPS:
        print(f"\tPASSED: {msg}")
        tests_passed += 1
    else:
        print(f"\tFAILED: {msg} (got {actual:.4f}, expected {expected:.4f})")

def assert_nan_or_inf(actual, msg):
    global tests_passed
    if math.isnan(actual.re) or math.isinf(actual.re) or \
       math.isnan(actual.im) or math.isinf(actual.im):
        print(f"\tPASSED: {msg}")
        tests_passed += 1
    else:
        print(f"\tFAILED: {msg} (got {actual.re:.2f}{actual.im:+.2f}i, expected NaN/Inf)")

def main():
    global tests_passed
    
    a = Complex(3.0, 4.0)
    b = Complex(1.0, 2.0)
    zero = Complex(0.0, 0.0)
    one = Complex(1.0, 0.0)
    
    print("\n=== Python Tests for Complex Library ===\n")
    
    assert_complex(lib.complex_add(a, b), Complex(4.0, 6.0),
                   "3+4i + 1+2i = 4+6i")
    assert_complex(lib.complex_add(a, zero), a,
                   "3+4i + 0 = 3+4i")
    
    assert_complex(lib.complex_sub(a, b), Complex(2.0, 2.0),
                   "3+4i - 1+2i = 2+2i")
    assert_complex(lib.complex_sub(a, zero), a,
                   "3+4i - 0 = 3+4i")
    assert_complex(lib.complex_sub(zero, a), Complex(-3.0, -4.0),
                   "0 - 3+4i = -3-4i")
    
    assert_complex(lib.complex_mul(a, b), Complex(-5.0, 10.0),
                   "(3+4i)*(1+2i) = -5+10i")
    assert_complex(lib.complex_mul(a, zero), zero,
                   "(3+4i)*0 = 0")
    assert_complex(lib.complex_mul(a, one), a,
                   "(3+4i)*1 = 3+4i")
    
    assert_complex(lib.complex_div(a, b), Complex(2.2, -0.4),
                   "(3+4i)/(1+2i) = 2.2-0.4i")
    assert_complex(lib.complex_div(a, one), a,
                   "(3+4i)/1 = 3+4i")
    assert_nan_or_inf(lib.complex_div(a, zero),
                      "(3+4i)/0 = NaN/Inf")
    
    assert_complex(lib.complex_mul_scalar(a, 2.0), Complex(6.0, 8.0),
                   "(3+4i)*2 = 6+8i")
    assert_complex(lib.complex_mul_scalar(a, 0.0), zero,
                   "(3+4i)*0 = 0")
    assert_complex(lib.complex_mul_scalar(a, -1.0), Complex(-3.0, -4.0),
                   "(3+4i)*(-1) = -3-4i")
    
    assert_double(lib.complex_modulus(a), 5.0,
                  "|3+4i| = 5")
    assert_double(lib.complex_modulus(zero), 0.0,
                  "|0| = 0")
    assert_double(lib.complex_modulus(Complex(-3.0, -4.0)), 5.0,
                  "|-3-4i| = 5")
    
    assert_double(lib.complex_arg(Complex(1.0, 1.0)), math.pi/4,
                  "arg(1+i) = π/4")
    assert_double(lib.complex_arg(Complex(1.0, 0.0)), 0.0,
                  "arg(1) = 0")
    assert_double(lib.complex_arg(Complex(0.0, 1.0)), math.pi/2,
                  "arg(i) = π/2")
    assert_double(lib.complex_arg(Complex(-1.0, 0.0)), math.pi,
                  "arg(-1) = π")
    assert_double(lib.complex_arg(zero), 0.0,
                  "arg(0) = 0")
    
    assert_complex(lib.complex_conj(a), Complex(3.0, -4.0),
                   "conj(3+4i) = 3-4i")
    assert_complex(lib.complex_conj(Complex(-3.0, -4.0)), Complex(-3.0, 4.0),
                   "conj(-3-4i) = -3+4i")
    assert_complex(lib.complex_conj(one), one,
                   "conj(5) = 5")
    
    print(f"\n=== RESULTS: {tests_passed}/{TOTAL_TESTS} tests passed ===\n")
    
    return 0 if tests_passed == TOTAL_TESTS else 1

if __name__ == "__main__":
    sys.exit(main())