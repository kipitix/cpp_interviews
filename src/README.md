# Исходники к методичке

Компилируемые, самодостаточные примеры кода (каждый файл содержит `main()` и проверки через `assert`), на которые ссылаются файлы из [`../docs/`](../docs/).

## `algorithms/`

Реализации типовых алгоритмических задач собеседований — см. [`../docs/cpp/11-algorithms-and-coding-problems.md`](../docs/cpp/11-algorithms-and-coding-problems.md).

Собрать и прогнать всё разом:

```bash
for f in algorithms/*.cpp; do
  g++ -std=c++17 -Wall -Wextra -o /tmp/example "$f" && /tmp/example
done
```
