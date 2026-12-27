# Калькулятор выражений

Проект по курсу C++: дерево арифметических выражений с одной переменной `x`,
которое строится из строки, вычисляется и печатается.

## Сборка

Нужен компилятор с поддержкой C++17 и CMake ≥ 3.16.

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

Получится два исполняемых файла: `expr_calculator` и `expression_tests`
(простые проверки без внешних зависимостей, запускаются также через `ctest`).

```bash
ctest --output-on-failure
```

## Использование

```bash
./expr_calculator "<выражение>" [x1] [x2]
```

- `выражение` — строка вида `x * (x - 2) * x + 1`;
- `x1`, `x2` — диапазон переменной (включительно), по умолчанию `-5 5`.

Пример:

```
$ ./expr_calculator "1000000*x*x*x*x*x/(x-1)" 0 10
Expression: ((((((1000000 * x) * x) * x) * x) * x) / (x - 1))

x       f
0       0
1       division by zero
2       32000000
3       121500000
4       341333333
5       overflow
6       overflow
7       overflow
8       overflow
9       overflow
10      overflow
```

Программа не падает ни на каком вводе: ошибки разбора (`ParsingError`) и
ошибки вычисления (`EvaluationError`, деление на ноль / переполнение `int32`)
перехватываются и печатаются человеку понятным текстом.

## Грамматика выражений

```
expr    := term (('+' | '-') term)*
term    := factor (('*' | '/') factor)*
factor  := '-' factor | primary
primary := number | 'x' | '(' expr ')'
```

Приоритет (по убыванию): унарный минус → `*`, `/` → `+`, `-`.
Пробелы в любом количестве допускаются везде, кроме середины числа.
Константы — целые числа, помещающиеся в `int32`; при переполнении на этапе
разбора выбрасывается `ParsingError`.

Разбор — рекурсивный спуск напрямую по строке (`Parser.h`/`Parser.cpp`),
без отдельного этапа токенизации, за один линейный проход.

## Структура репозитория

```
include/
  Expression.h    — иерархия узлов выражения + перегруженные операторы
  Parser.h        — интерфейс парсера
  Checked.h       — арифметика int с проверкой на переполнение
  Errors.h        — ParsingError / EvaluationError
src/
  Expression.cpp  — реализация operator<< / operator== / operator!=
  Parser.cpp      — реализация парсера
  main.cpp        — CLI: разбор аргументов, вывод таблицы значений
tests/
  tests.cpp       — проверки основных сценариев (без внешних фреймворков)
```

## Пример использования API напрямую (без парсера)

```cpp
#include "Expression.h"

auto expr = std::make_unique<Subtract>(
    std::make_unique<Multiply>(
        std::make_unique<Const>(2),
        std::make_unique<Variable>()
    ),
    std::make_unique<Const>(3)
);

expr->Evaluate(5);     // 7
expr->ToString();      // "((2 * x) - 3)"
std::cout << *expr;    // то же самое через operator<<
```

У каждого узла есть `EvaluateDouble(double x)` — то же дерево, построенное
один раз, можно вычислить и в `int` (с проверкой на переполнение), и в
`double`, без каких-либо изменений в парсере или структуре классов.
