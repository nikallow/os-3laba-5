# ЛР5. Динамические библиотеки

Вариант 21.

## Сборка

```sh
cmake --preset debug
cmake --build --preset debug
```

Для сборки с ASan и UBSan используется пресет `asan`.

## Запуск

```sh
cd build/debug
./program1 < ../../program1.txt
./program2 < ../../program2.txt
```

- `1 A B` - количество простых чисел на отрезке [A, B].
- `2 N a1 ... aN` - сортировка массива из N элементов.
- `0` - переключение библиотеки в `program2`.
- Ctrl+D - завершение интерактивного ввода.

Проверка простых чисел из корня проекта: `uv run --with sympy primes.py`.

## Strace

Из `build/debug`:

```sh
cat ../../program1.txt | strace -f -yy -s 256 -o ../../report/inc/program1.strace ./program1
cat ../../program2.txt | strace -f -yy -s 256 -o ../../report/inc/program2.strace ./program2
```

## Отчёт

Из корня проекта:

```sh
docker build -t laba5-report report
docker run --rm --user "$(id -u):$(id -g)" -v "$PWD:/work:Z" laba5-report
```
