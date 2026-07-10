# Категории значений и семантика перемещения

## lvalue и rvalue

- **lvalue** — то, что имеет конкретный адрес в памяти и, как правило, имя ("у чего есть имя").
- **rvalue** — временный объект без постоянного адреса ("у чего нет имени"): литералы, результат выражения, возврат функции по значению.

```cpp
int x = 5;  // x — lvalue, 5 — rvalue (pure rvalue / prvalue)
int(10);    // тоже rvalue
```

Формально в C++11+ есть три базовые категории и две составные:

- `lvalue`
- `xvalue` (expiring value — "истекающее" значение, например результат `std::move`)
- `prvalue` (pure rvalue)
- `rvalue` = `prvalue` + `xvalue`
- `glvalue` (generalized lvalue) = `lvalue` + `xvalue`

Главное отличие с практической точки зрения: объекты категории rvalue можно **переместить** (украсть их внутренние ресурсы), объекты lvalue в общем случае приходится **копировать**, если явно не указано иное.

## Ссылки на rvalue и зачем они нужны

`T&&` — ссылка на rvalue (rvalue reference). Основное практическое применение — перегрузка функций для оптимизации через перемещение вместо копирования:

```cpp
class Dog { public: Dog() {} };

int main() {
  int a;              // lvalue
  Dog rex;             // lvalue

  int& simpleRef = a;        // lvalue ref -> lvalue: OK
  const int& constRef = a;   // const lvalue ref -> и lvalue, и rvalue: OK

  int&& rValRef = a;         // ОШИБКА: rvalue ref не может связаться с lvalue
  int&& rValRef2 = 5;        // OK: 5 — rvalue
}
```

Правило: rvalue нельзя передать в неконстантный lvalue-параметр:

```cpp
void inc(int& n) { n++; }
inc(3); // ОШИБКА: 3 — rvalue

void inc(const int& n) { }
inc(3); // OK
```

## `std::move`

`std::move` **не перемещает** ничего сам по себе — это чистое приведение типа к rvalue-ссылке. Внутри убираются любые ссылки из входного типа и подставляется `&&`:

```cpp
template<typename _Tp>
inline typename std::remove_reference<_Tp>::type&&
move(_Tp&& __t)
{ return static_cast<typename std::remove_reference<_Tp>::type&&>(__t); }
```

Реальное перемещение выполняет тот конструктор/оператор перемещения, которому передан результат `std::move` — именно он "ворует" внутренние ресурсы источника, оставляя источник в валидном, но неопределённом состоянии.

```cpp
std::string str = "Hello world!";
std::vector<std::string> v;
v.push_back(std::move(str));
// str теперь пуст, содержимое перешло в v без копирования
```

Без `std::move` контейнер скопировал бы строку целиком.

## Reference collapsing (склейка ссылок)

Когда при подстановке шаблонного параметра образуется "ссылка на ссылку", действует правило свёртки:

```
T&   &   -> T&
T&   &&  -> T&
T&&  &   -> T&
T&&  &&  -> T&&
```

Итоговая ссылка получается rvalue-ссылкой только тогда, когда **обе** свёртываемые ссылки были rvalue-ссылками — во всех остальных случаях результат lvalue.

### Универсальная ссылка (forwarding reference)

```cpp
template<typename T>
void foo(T&& t) {}
```

Здесь `T&&` — это не "ссылка на rvalue" в чистом виде, а универсальная (forwarding) ссылка, потому что `T` выводится:

- при вызове `foo` от lvalue типа `A` → `T` выводится как `A&`, и после свёртки параметр становится `A&`;
- при вызове `foo` от rvalue типа `A` → `T` выводится как `A`, параметр остаётся `A&&`.

## `std::forward` и perfect forwarding

`std::move` безусловно приводит аргумент к rvalue. Проблема: внутри шаблонной функции с универсальной ссылкой мы не знаем, был ли передан lvalue или rvalue — а хотим передать его *дальше* с сохранением исходной категории. Для этого нужен `std::forward`:

```cpp
template<typename T>
T&& forward(T&& param)
{
  if (is_lvalue_reference<T>::value)
    return param;
  else
    return move(param);
}
```

- если ссылка была передана как rvalue — `forward` ведёт себя как `std::move`, и rvalue передаётся дальше как rvalue;
- если была передана как lvalue — возвращается как lvalue, без приведения.

Идиома "прямой передачи" (perfect forwarding):

```cpp
template <typename T>
void f(T&& arg) {
  g(std::forward<T>(arg));
}
```

Смысл — пробросить аргумент через шаблонную функцию `f` в функцию `g`, сохранив его исходную категорию значения (lvalue остаётся lvalue, rvalue остаётся rvalue), что было бы невозможно при обычной свёртке ссылок без `std::forward`.

## `decltype`

Определяет тип выражения на этапе компиляции. Особенно полезен вместе с `auto`:

```cpp
auto c = 0;     // тип c — int
auto d = c;     // тип d — int
decltype(c) e;  // тип e — тот же, что у c, то есть int
```

## `declval<T>()`

Создаёт "значение" типа `T` для использования внутри `decltype`, не требуя, чтобы у `T` был конструктор по умолчанию (или вообще какой-либо конструктор) — сам вызов никогда не происходит, работа идёт только на уровне типов на этапе компиляции.

```cpp
struct foo
{
  foo() = delete;
  int bar() { return 200; }
};

int main()
{
  // decltype(foo().bar()) не скомпилируется — foo() требует конструктор по умолчанию
  decltype(std::declval<foo>().bar()) n = 500; // OK, тип — int
}
```

## `typedef` vs `using`

Обе конструкции создают синоним типа, но:

- `using` появился в C++11 и умеет то, чего не умеет `typedef`, — **шаблоны псевдонимов** (alias templates);
- `typedef` — наследие чистого C, шаблонов не поддерживает вообще.

```cpp
typedef float (*func_ptr)(int);
using func_ptr = float (*)(int);   // эквивалентно, синтаксис читается слева направо
```

Синоним для шаблонного типа — там, где `using` выигрывает явно:

```cpp
// через using — напрямую
template<typename T>
using MyAllocList = std::list<T, MyAlloc<T>>;

MyAllocList<Widget> lw;
```

```cpp
// через typedef — обходной путь через вложенный тип
template<typename T>
struct MyAllocList {
  typedef std::list<T, MyAlloc<T>> type;
};

MyAllocList<Widget>::type lw;
```

## `constexpr`

- Не гарантирует вычисление на этапе компиляции — это лишь позволяет компилятору вычислить значение на этапе компиляции, если это возможно.
- Если аргументы известны на этапе компиляции — вычисление произойдёт compile-time; если нет — компилятор откатится на вычисление в рантайме.
- В C++17 внутри `constexpr`-функций разрешены циклы (в C++11 — только рекурсия), что упрощает многие compile-time алгоритмы (см. пример со `switch` по строке в [11-algorithms-and-coding-problems.md](11-algorithms-and-coding-problems.md#switch-по-строке-c11)).
