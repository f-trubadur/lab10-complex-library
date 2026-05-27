/**
 * @file complex.h
 * @brief Библиотека для работы с комплексными числами
 *
 * Предоставляет операции сложения, вычитания, умножения, деления,
 * умножения на скаляр, вычисления модуля, аргумента и комплексно-сопряжённого числа.
 *
 * @author Зеленский О.Д. ВТ-251
 * @version 1.0.0
 */

#ifndef COMPLEX_H
#define COMPLEX_H

 /**
  * @brief Структура комплексного числа
  *
  * Представляет комплексное число в алгебраической форме z = re + im*i
  */
typedef struct {
    double re;
    double im;
} complex_t;

/**
 * @brief Сложение двух комплексных чисел
 *
 * @param a Первое слагаемое
 * @param b Второе слагаемое
 * @return complex_t Сумма a + b
 */
complex_t complex_add(complex_t a, complex_t b);

/**
 * @brief Вычитание двух комплексных чисел
 *
 * @param a Уменьшаемое
 * @param b Вычитаемое
 * @return complex_t Разность a - b
 */
complex_t complex_sub(complex_t a, complex_t b);

/**
 * @brief Умножение двух комплексных чисел
 *
 * @param a Первый множитель
 * @param b Второй множитель
 * @return complex_t Произведение a * b
 */
complex_t complex_mul(complex_t a, complex_t b);

/**
 * @brief Деление двух комплексных чисел
 *
 * @param a Делимое
 * @param b Делитель
 * @return complex_t Частное a / b
 * @warning При делении на ноль возвращает NaN (Not a Number)
 */
complex_t complex_div(complex_t a, complex_t b);

/**
 * @brief Умножение комплексного числа на вещественный скаляр
 *
 * @param a Комплексное число
 * @param scalar Вещественный скаляр
 * @return complex_t Произведение a * scalar
 */
complex_t complex_mul_scalar(complex_t a, double scalar);

/**
 * @brief Вычисление модуля комплексного числа
 *
 * @param z Комплексное число
 * @return double Модуль |z| = sqrt(re^2 + im^2)
 */
double complex_modulus(complex_t z);

/**
 * @brief Вычисление аргумента комплексного числа
 *
 * @param z Комплексное число
 * @return double Аргумент arg(z) в радианах, диапазон (-pi, pi]
 */
double complex_arg(complex_t z);

/**
 * @brief Вычисление комплексно-сопряжённого числа
 *
 * @param z Комплексное число
 * @return complex_t Сопряжённое число (re, -im)
 */
complex_t complex_conj(complex_t z);

#endif