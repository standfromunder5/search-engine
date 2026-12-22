## Сборка проекта:

`cmake -S . -B build -DCMAKE_BUILD_TYPE=Release`

`cmake --build build`

### Отладочная сборка:

`cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug`

`cmake --build build-debug`

## Запуск:

`./build/search search --docs <file> [<file> ...] --query \"<query>\" [--top K]`

## Добавление пользовательского формата файла:

1. Объявить класс-наследник DocumentReader в файле xxx-reader.hpp
2. Реализовать для него метод read
3. В document-reader.cpp добавить строку `add(".xxx", std::make_unique<XxxReader>());` в конструктор ReaderReg
4. Добавить реализацию xxx-reader.cpp в CMakeLists.txt:
```cpp
add_library(search_lib
    ...
    src/xxx-reader.cpp
)
```

## Запуск юнит-тестов (запускать в отладочой сборке):

`ctest --test-dir build-debug --output-on-failure`