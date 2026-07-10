# Типовые алгоритмические задачи собеседований

Код-примеры для большинства задач ниже продублированы в [`src/algorithms/`](../../src/algorithms/) в виде компилируемых файлов.

## Переворот числа

Вход `456`, выход `654`:

```cpp
int reverse_int(int a)
{
  int result = 0;
  while (a > 0)
  {
    int digit = a % 10;
    a /= 10;
    result = result * 10 + digit;
  }
  return result;
}
```

## Переворот строки (C-строка, указатель на `char`)

Вход `"abcde"`, выход `"edcba"`:

```cpp
void reverse_str(char* str)
{
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++)
    std::swap(str[i], str[(len - 1) - i]);
}
```

## Переворот строки (`std::string`)

```cpp
// Вариант 1 — вручную
void reverse_str(std::string& s)
{
  for (int i = 0, len = s.length(); i < len / 2; i++)
    std::swap(s[i], s[(len - 1) - i]);
}

// Вариант 2 — стандартный алгоритм (предпочтительно)
std::string foo("foo");
std::reverse(foo.begin(), foo.end());
```

## Сортировка пузырьком

Базовая версия на C, сложность O(n²):

```c
void bubble(int* a, int n)
{
  for (int i = n - 1; i > 0; i--)
    for (int j = 0; j < i; j++)
      if (a[j] > a[j + 1])
        std::swap(a[j], a[j + 1]);
}
```

Шаблонная версия на C++:

```cpp
template<typename T>
void bubble_sort(T array[], std::size_t size)
{
  for (std::size_t i = 0; i < size - 1; i++)
    for (std::size_t j = 0; j < size - i - 1; j++)
      if (array[j + 1] < array[j])
        std::swap(array[j], array[j + 1]);
}
```

Улучшенная версия с ранним выходом, если массив уже отсортирован (флаг `exit`):

```cpp
void bubbleSort(int* arr, int n)
{
  bool sorted = false;
  while (!sorted)
  {
    sorted = true;
    for (int i = 0; i < n - 1; i++)
      if (arr[i] > arr[i + 1])
      {
        std::swap(arr[i], arr[i + 1]);
        sorted = false; // была перестановка — ещё не факт, что отсортировано
      }
  }
}
```

## Факториал

Итеративно:

```cpp
int my_fact(int n)
{
  if (n < 0) return 0; // либо бросить исключение / assert
  int result = 1;
  for (int i = 1; i <= n; i++) result *= i;
  return result;
}
```

Рекурсивно:

```cpp
int my_fact(int n)
{
  return (n <= 1) ? 1 : n * my_fact(n - 1);
}
```

На шаблонах (вычисление на этапе компиляции):

```cpp
template<unsigned N> struct factorial {
  static const unsigned value = N * factorial<N - 1>::value;
};
template<> struct factorial<0> {
  static const unsigned value = 1;
};

const unsigned f5 = factorial<5>::value; // 120, вычислено компилятором
```

## Возведение в степень

Простая итеративная версия без учёта отрицательных степеней:

```cpp
int my_pow(int base, unsigned int power)
{
  int result = 1;
  for (unsigned int i = 0; i < power; i++)
    result *= base;
  return result;
}
```

С учётом отрицательных степеней (`2^-2 = 1/4`):

```cpp
int my_pow(int base, int power)
{
  if (power < 0) power = -power;
  int result = 1;
  for (int i = 0; i < power; i++) result *= base;
  if (power < 0) result = 1 / result; // условие не сработает — power уже положительный, ошибка исходника
  return result;
}
```

Быстрое возведение в степень (бинарное возведение, O(log n) вместо O(n)) — рекурсивный вариант:

```cpp
double my_pow(double x, int N)
{
  if (N < 0) return 1 / my_pow(x, -N);
  if (N == 0) return 1;
  if (N % 2 == 0)
  {
    double half = my_pow(x, N / 2);
    return half * half;
  }
  return my_pow(x, N - 1) * x;
}
```

Тот же алгоритм на шаблонах, для compile-time вычисления при известной степени `N`:

```cpp
template<int N, typename T>
typename std::enable_if<(N < 0), T>::type
pow(T x) { return 1 / pow<-N>(x); }

template<int N, typename T>
typename std::enable_if<(N == 0), T>::type
pow(T x) { return 1; }

template<int N, typename T>
typename std::enable_if<(N > 0) && (N % 2 == 0), T>::type
pow(T x) { T p = pow<N / 2>(x); return p * p; }

template<int N, typename T>
typename std::enable_if<(N > 0) && (N % 2 == 1), T>::type
pow(T x) { return pow<N - 1>(x) * x; }

auto y = pow<3>(x); // пример вызова
```

## Биномиальные коэффициенты на шаблонах

```cpp
template<unsigned N, unsigned K>
struct C {
  static const unsigned value =
      factorial<N>::value / factorial<K>::value / factorial<N - K>::value;
};

const unsigned i = C<5, 2>::value; // 10
```

## `atoi` "своими руками"

Явный `switch` по цифрам:

```cpp
int myAtoi(const std::string& a)
{
  int result = 0;
  for (char c : a)
  {
    result *= 10;
    switch (c)
    {
      case '0': result += 0; break;
      case '1': result += 1; break;
      // ...
      case '9': result += 9; break;
    }
  }
  return result;
}
```

Компактнее — через арифметику с кодами символов:

```cpp
int myAtoi(const std::string& a)
{
  int result = 0;
  for (char c : a)
    result = result * 10 + (c - '0');
  return result;
}
```

## Двоичный (бинарный) поиск

Работает только на **отсортированном** массиве. На каждом шаге сравниваем искомый элемент со средним элементом текущего диапазона и отбрасываем половину, в которой его точно нет. Сложность — O(log n).

```cpp
int binary_find(int n, int* x, int target)
{
  int left = 0, right = n - 1;
  while (true)
  {
    if (left > right) return -1; // не найдено
    int mid = left + (right - left) / 2;
    if (x[mid] < target)      left = mid + 1;
    else if (x[mid] > target) right = mid - 1;
    else                       return mid;
  }
}
```

## Обнаружение цикла в связном списке

Задача: определить, закольцован ли связный список.

Известные подходы:

1. **Алгоритм "Черепахи и Зайца" (Флойд)** — два указателя движутся по списку с разной скоростью (один на 1 узел за шаг, другой — на 2). Если список зациклен, быстрый указатель рано или поздно догонит медленный внутри цикла; если список конечен — быстрый указатель первым дойдёт до `nullptr`. Память O(1), время O(n).
2. **Алгоритм Брента** — основан на идее экспоненциального поиска, в среднем эффективнее алгоритма Флойда по числу сравнений.
3. **С разворотом ссылок** — проходя список, разворачивать `next` на предыдущий узел; если снова дойти до исходного начала — список был зациклен. После проверки список нужно развернуть обратно.
4. **Наивный подход** — для каждого элемента считать число шагов от начала списка; если для двух разных обходов число шагов "к текущему" и "к следующему" элементу не монотонно растёт — есть цикл. Память O(1), но время O(n²) — хуже алгоритма Флойда.

## Является ли строка анаграммой другой

Пример: `automobile` и `abeilmootu` — анаграммы (перестановка тех же символов).

**Способ 1 — сортировка строк.** Отсортировать обе строки посимвольно и сравнить результат:

```java
String sort(String s) {
    char[] content = s.toCharArray();
    java.util.Arrays.sort(content);
    return new String(content);
}

boolean permutation(String s, String t) {
    return s.length() == t.length() && sort(s).equals(sort(t));
}
```

Сложность — O(n log n) из-за сортировки.

**Способ 2 — подсчёт счётчиков символов.** У анаграмм совпадают частоты каждого символа. Строим массив счётчиков по первой строке, декрементируем по второй — если что-то ушло в минус, это не анаграмма:

```java
boolean permutation(String s, String t) {
    if (s.length() != t.length()) return false;

    int[] letters = new int[256];
    for (char c : s.toCharArray()) letters[c]++;

    for (int i = 0; i < t.length(); i++)
        if (--letters[t.charAt(i)] < 0) return false;

    return true;
}
```

Сложность — O(n), быстрее сортировки.

## `switch` по строке (C++11)

В C++ нет встроенной поддержки `switch` по `std::string` — но её можно эмулировать через `constexpr`-хеширование строки на этапе компиляции (ограничение — обычно строки не длиннее ~9 символов из-за диапазона хеша):

```cpp
constexpr bool str_is_correct(const char* const str)
{
  return (static_cast<signed char>(*str) > 0) ? str_is_correct(str + 1) : (*str ? false : true);
}

typedef unsigned char uchar;
typedef unsigned long long ullong;

constexpr ullong str_hash(const char* const str, const uchar current_len)
{
  return *str ? (raise_128_to(current_len - 1) * static_cast<uchar>(*str)
                 + str_hash(str + 1, current_len - 1))
              : 0;
}

#define CASE(str) \
  static_assert(str_is_correct(str), "CASE string contains wrong characters"); \
  case str_hash(str, sizeof(str) - 1)

#define SWITCH(str) switch(str_hash_for_switch(str))
```

Использование:

```cpp
SWITCH(month)
{
  CASE("february"):
    days = "28 or 29";
    break;
  default:
    days = "?";
    break;
}
```

Начиная с C++17, внутри `constexpr`-функций разрешены циклы (в C++11 — только рекурсия), что упрощает реализацию таких compile-time хешей.

Рабочий, компилируемый пример на основе хеша FNV-1a (более простого и без исторических опечаток оригинальных заметок) — [`src/algorithms/switch_on_string.cpp`](../../src/algorithms/switch_on_string.cpp).
