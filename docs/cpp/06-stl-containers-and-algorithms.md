# Контейнеры и алгоритмы STL

## Обзор контейнеров

**Последовательные контейнеры**
- `array` — статический непрерывный массив
- `vector` — динамический непрерывный массив
- `deque` — двусторонняя очередь
- `forward_list` — односвязный список
- `list` — двусвязный список

**Ассоциативные контейнеры**
- `set` — уникальные ключи, отсортированные
- `map` — пары ключ-значение, ключи уникальны и отсортированы
- `multiset` — ключи, отсортированные, допускаются дубликаты
- `multimap` — пары ключ-значение, отсортированные по ключу, ключи могут повторяться

**Неупорядоченные ассоциативные контейнеры**
- `unordered_set` — уникальные ключи, хеш-таблица
- `unordered_map` — пары ключ-значение, хеш-таблица, ключи уникальны
- `unordered_multiset` / `unordered_multimap` — то же самое, но с дубликатами ключей

**Адаптеры контейнеров**
- `stack` — LIFO поверх другого контейнера
- `queue` — FIFO поверх другого контейнера
- `priority_queue` — очередь с приоритетом

## `map` vs `unordered_map`

| | `map` | `unordered_map` |
|---|---|---|
| Внутренняя структура | красно-чёрное дерево | хеш-таблица |
| Порядок обхода | отсортированный по ключу | не определён |
| Сложность вставки/поиска | O(log n) | амортизированное O(1), в худшем случае (много коллизий) — до O(n) |

## Сложность операций вставки в `map`

Амортизированное O(1) для хеш-таблиц характерно для `unordered_map`; для `map` (красно-чёрное дерево) вставка — гарантированное O(log n). Для `unordered_map`: без коллизий — O(1), при коллизиях бакет вырождается в список — до O(n) в худшем случае.

## Требования к ключу ассоциативного контейнера

Чтобы использовать пользовательский тип как ключ `std::map`/`std::set`, нужно определить `operator<` (либо передать отдельный компаратор третьим параметром шаблона для `map`, вторым для `set`):

```cpp
bool operator<(const Class& _that) const
{
  if (this->param_1 != _that.param_1)
    return this->param_1 < _that.param_1;
  if (this->param_2 != _that.param_2)
    return this->param_2 < _that.param_2;
  // ...
  return this->param_N < _that.param_N;
}
```

Операторы `>`, `==`, `!=` для упорядочивания в ассоциативных контейнерах не нужны — STL выводит эквивалентность из одного `operator<`: `a` и `b` эквивалентны, если `!(a < b) && !(b < a)`.

Для `unordered_map`/`unordered_set` вместо `operator<` нужны `operator==` и специализация `std::hash<T>`.

## Шаблонные параметры контейнеров

```cpp
template<class Key, class Compare = std::less<Key>, class Allocator = std::allocator<Key>>
class set;

template<class Key, class T, class Compare = std::less<Key>,
         class Allocator = std::allocator<std::pair<const Key, T>>>
class map;

template<class Key, class Hash = std::hash<Key>, class KeyEqual = std::equal_to<Key>,
         class Allocator = std::allocator<Key>>
class unordered_set;

template<class Key, class T, class Hash = std::hash<Key>, class KeyEqual = std::equal_to<Key>,
         class Allocator = std::allocator<std::pair<const Key, T>>>
class unordered_map;
```

- **Третий параметр `map`** — функция-компаратор (по умолчанию `std::less<>`, можно заменить на `std::greater<>` для обратного порядка).
- **Четвёртый параметр `map`** — аллокатор.

```cpp
std::map<std::string, int, std::greater<>> myMap;
myMap["A"] = 90; myMap["C"] = 9; myMap["B"] = 99;
// порядок для greater<>: C, B, A
// порядок для less<> (по умолчанию): A, B, C
```

## `operator[]` vs `at()`

- `vector::at(i)` бросает `std::out_of_range` при выходе за границы.
- `vector::operator[](i)` не проверяет границы — неопределённое поведение при выходе за пределы, но это же делает его быстрее.
- Аналогично `QStringList::at(i)` быстрее `list[i]`, так как `operator[]` в некоторых Qt-контейнерах может вызывать глубокое копирование (detach) при неконстантном доступе — `at()` этого гарантированно не делает.

## Идиома erase-remove

`std::remove`/`std::remove_if` не уменьшают размер контейнера — они лишь **сдвигают** нужные элементы в начало диапазона и возвращают итератор на первый "мусорный" элемент после сдвига. Физическое удаление делает последующий `erase`:

```cpp
#include <algorithm>
vec.erase(std::remove(vec.begin(), vec.end(), 8), vec.end());
```

Пример механики на векторе `{1 2 3 1 2 3 1 2 3}`, удаляем `2`:

```
Исходный: 1 2 3 1 2 3 1 2 3
Шаг 1: дошли до 2, сдвигаем следующие элементы на его место
Шаг 2: 1 3 1 3 1 3 ? ? ?   (в хвосте — "мусорные" значения, содержимое не гарантировано)
remove() возвращает итератор на первый мусорный элемент (первый ?)
erase(тот_итератор, vec.end()) удаляет хвост — итог: {1 3 1 3 1 3}
```

Для `std::list` это не нужно — у него есть собственный метод `remove()`, который сразу удаляет элементы (переставляя ссылки, без сдвига данных), поэтому `erase` вызывать не требуется:

```cpp
list.remove(8); // удалит все элементы со значением 8, эффективно (без сдвига памяти)
```

## `std::find` / `std::count_if` вместо ручного цикла

Плохо — ручной цикл с состоянием:

```cpp
bool findTrainNumberInContainer(const QVector<StationScheduleInfo>& vec, int trainNumber, int& countStops)
{
  bool isNumberFound = false;
  for (auto a : vec)
  {
    if (countStops > 0 && !isNumberFound)
      return true;
    isNumberFound = (a.trainNum() == trainNumber);
    if (isNumberFound)
      countStops++;
  }
  return false;
}
```

Лучше — стандартный алгоритм читаемее и меньше подвержен ошибкам в ручной логике:

```cpp
countStops = std::count_if(vec.begin(), vec.end(),
    [&](const StationScheduleInfo& elem) { return elem.trainNum() == trainNumber; });
return countStops > 0;
```

## Особые контейнеры Boost (не входят в STL)

- Списки: массив, односвязный список, двусвязный список, список с пропусками (skip list)
- Деревья: B-дерево, дерево двоичного поиска, AVL-дерево, красно-чёрное дерево, куча
- Графы: ориентированный граф, ориентированный ациклический граф (DAG), бинарная диаграмма решений, гиперграф
- Прочее: хеш-таблица, стек, `boost::circular_buffer`

См. также [12-databases-and-data-structures.md](12-databases-and-data-structures.md) про деревья и хеш-таблицы более подробно.
