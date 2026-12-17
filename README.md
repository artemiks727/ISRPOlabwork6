# Водяной знак на BMP

![CI](https://github.com/artemiks727/ISRPOlabwork6/actions/workflows/ci.yml/badge.svg)

Программа на C++ накладывает водяной знак (второе изображение) на BMP и сохраняет результат в новый файл.
Поддерживаются 24-битные BMP без сжатия.

## Структура
- `lib/bmp.*`: чтение и запись BMP
- `lib/watermark.*`: наложение водяного знака
- `bin/main.cpp`: консольная программа
- `tests/`: тесты
- `examples/`: примеры изображений

## Сборка
Нужны CMake 3.24+ и компилятор с поддержкой C++23.

```sh
cmake -S . -B build
cmake --build build
```

## Запуск
```sh
./build/bin/lab6 examples/original.bmp examples/watermark.bmp result.bmp
```

## Алгоритм
`new = original * 0.7 + mark * 0.3` для каждого канала. Знак размещается по центру;
если он больше изображения, используется его центральная часть.

## Тесты
```sh
ctest --test-dir build --output-on-failure
```
Тесты на GoogleTest проверяют смешивание цветов, положение знака, обработку ошибок,
а также сохранение и повторную загрузку BMP.

## Результат
| Исходное | Водяной знак | Результат |
|---|---|---|
| ![](examples/original.bmp) | ![](examples/watermark.bmp) | ![](examples/expected.bmp) |

## Команда
- artemiks727: структура проекта, класс BMP
- maryana: наложение водяного знака
- MaxDemidov08: интеграция, тесты, CI, документация

## Технологии и цели
C++23, CMake, GoogleTest, Git, GitHub Actions. Цели проекта: Вести совместную разработку через Git и настраивать CI.

## Возможные улучшения
Выбор прозрачности и позиции через аргументы, поддержка 32-битных BMP и других форматов.
