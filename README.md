# Кейс-задача № 4: Юнит-тесты (GoogleTest)

Реализация интерфейсов и модульных тестов на C++ с использованием фреймворка GoogleTest / GoogleMock для структур данных:
- `IQueue` (`push`, `pop`)
- `IHeap` (`push`, `pop`)
- `IBinaryTree` (`push`, `pop`, `search`)

## Сборка и запуск тестов

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure