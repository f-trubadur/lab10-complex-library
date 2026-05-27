# Лабораторная работа №10

## Тема
Подготовка прикладной библиотеки на языке С

## Вариант задания
№10. Разработать библиотеку для работы с комплексными числами. Реализовать структуру
*complex_t*, операции сложения, вычитания, умножения, деления комплексных чисел, умножения
комплексного числа на вещественный скаляр, вычисления модуля, аргумента и комплексно-
сопряжённого числа.

## Краткое описание

Библиотека *libcomplex.so* предоставляет функции для работы с комплексными числами
в алгебраической форме _z = re + im*i_.

### Доступные операции

| Операция | Функция |
|----------|---------|
| Сложение | `complex_add(a, b)` |
| Вычитание | `complex_sub(a, b)` |
| Умножение | `complex_mul(a, b)` |
| Деление | `complex_div(a, b)` |
| Умножение на скаляр | `complex_mul_scalar(a, scalar)` |
| Модуль | `complex_modulus(z)` |
| Аргумент | `complex_arg(z)` |
| Сопряжённое | `complex_conj(z)` |

## Сборка

```bash
make all          # сборка библиотеки
make test-c       # запуск C-тестов
make test-py      # запуск Python-тестов
make docs         # генерация документации (HTML)
make clean        # очистка
```

## Документация
После выполнения *make docs* документация будет сгенерирована в формате HTML:
*docs/html/index.html*.
Используйте *make docs-open* для просмотра.

## Использование из C
```C
#include "complex.h"

complex_t a = {3.0, 4.0};
complex_t b = {1.0, 2.0};
complex_t sum = complex_add(a, b);
```
## Использование из Python
```python
import ctypes
from ctypes import CDLL, Structure, c_double

lib = CDLL("./build/libcomplex.so")

class Complex(Structure):
    _fields_ = [("re", c_double), ("im", c_double)]

a = Complex(3.0, 4.0)
b = Complex(1.0, 2.0)
sum_ab = lib.complex_add(a, b)
```
