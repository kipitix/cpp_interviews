# Паттерны проектирования

## Список часто спрашиваемых паттернов

Синглтон, Стратегия, Фабричный метод, Фасад, Наблюдатель (Observer), Слушатель (Listener), Получатель (Receiver), Фабрика, Декоратор, Мост, Строитель, Команда, Состояние, Прокси.

## Многокомпонентные архитектурные паттерны

- **MVC** (Model-View-Controller): Controller изменяет Model → Model уведомляет об изменении → View обновляется.
- **MVP** (Model-View-Presenter).
- **MVVM** (Model-View-ViewModel).
- **MVPVM** (Model-View-Presenter-ViewModel).

```mermaid
flowchart LR
    User -->|воздействует| Controller
    Controller -->|изменяет| Model
    Model -->|уведомляет об изменении| View
    View -->|обновляет отображение| User
```

## Singleton

### Плюсы и минусы

**Плюсы:**
- класс сам контролирует создание единственного экземпляра;
- паттерн легко адаптировать под создание фиксированного числа экземпляров;
- можно наследоваться от Singleton-базы.

**Минусы:**
- в многопоточном приложении с несколькими взаимозависимыми синглтонами реализация может резко усложниться (порядок инициализации, порядок разрушения).

### Проблема потокобезопасной инициализации

Что если два (или более) потока одновременно первыми обращаются за экземпляром синглтона?

- **C++03** ($6.7.4) — стандарт вообще не оговаривал многопоточность при инициализации статических локальных переменных. Компилятор для одного потока мог начать инициализацию, а для второго — вернуть указатель на ещё не полностью проинициализированный объект.
- **C++11** ($6.7.4) — стандарт явно гарантирует: если поток входит в объявление переменной, пока она инициализируется другим потоком, он обязан **дождаться** завершения инициализации; при этом реализация не должна допускать deadlock. Это и есть потокобезопасность синглтона Мейерса в современном C++ — без единой явной блокировки в коде.

Поддержка на практике: MSVC — начиная с Visual Studio 2015, GCC — начиная с GCC 4.3.

### Эволюция реализаций

**1. Небезопасная функция-синглтон:**

```cpp
template<typename T>
T& single()
{
  static T t; // до C++11 инициализация НЕ гарантированно потокобезопасна
  return t;
}
```

**2. Небезопасный класс-синглтон (ручное управление указателем):**

```cpp
class Singleton
{
  static Singleton* p_instance;
  Singleton() {}
  Singleton(const Singleton&);
  Singleton& operator=(Singleton&);
public:
  static Singleton* getInstance()
  {
    if (!p_instance)                 // гонка: два потока могут пройти проверку одновременно
      p_instance = new Singleton();
    return p_instance;
  }
};
Singleton* Singleton::p_instance = nullptr;
```

**3. Синглтон Мейерса (Meyers' Singleton)** — статическая локальная переменная внутри функции. В C++11+ потокобезопасен благодаря гарантии стандарта из `$6.7.4`, до C++11 — не потокобезопасен:

```cpp
class Singleton
{
  Singleton() {}
  Singleton(const Singleton&);
  Singleton& operator=(Singleton&);
public:
  static Singleton& getInstance()
  {
    static Singleton instance; // C++11+: инициализация потокобезопасна "из коробки"
    return instance;
  }
};
```

**4. Double-Checked Locking Pattern (DCLP, он же "синглтон Дейкстры")** — исторически использовался до C++11, чтобы не платить цену блокировки на каждый вызов, когда объект уже инициализирован:

```cpp
template<typename T>
T& singleUnsafe() { static T t; return t; }

template<typename T>
T& single()
{
  static T* volatile pt;
  if (pt == nullptr)               // первая проверка без лока — быстрый путь
  {
    T* tmp;
    {
      StaticLock lock;             // лок только на время самой инициализации
      tmp = &singleUnsafe<T>();
    }
    pt = tmp;
  }
  return *pt;
}
```

Идея DCLP: проверить условие "уже инициализирован?" дважды — один раз без блокировки (быстрый путь для уже готового объекта), и повторно уже под блокировкой (на случай, если несколько потоков одновременно прошли первую проверку). До появления гарантий C++11 и барьеров памяти этот паттерн был подвержен тонким гонкам на некоторых архитектурах при недостаточно строгих barrier'ах — отсюда и статья Скотта Мейерса "C++ and the Perils of Double-Checked Locking".

## Observer

Наблюдатель подписывается на изменения субъекта и получает уведомление при их наступлении. Ниже — иллюстрация смежной темы, часто всплывающей вместе с Observer на собеседованиях: чтобы тип можно было использовать как ключ `std::map`, ему нужен `operator<` (см. также [06-stl-containers-and-algorithms.md](06-stl-containers-and-algorithms.md#требования-к-ключу-ассоциативного-контейнера)):

```mermaid
classDiagram
    class Subject {
        +attach(Observer)
        +detach(Observer)
        +notify()
    }
    class Observer {
        <<interface>>
        +update()
    }
    class ConcreteObserverA
    class ConcreteObserverB

    Subject o-- Observer : уведомляет
    Observer <|.. ConcreteObserverA
    Observer <|.. ConcreteObserverB
```

```cpp
struct Point {
  Point(int x, int y) : X(x), Y(y) {}

  bool operator<(const Point& that) const
  {
    if (this->X < that.X) return true;
    if (this->X == that.X) return this->Y < that.Y;
    return false;
  }

  bool operator==(const Point& that) const
  {
    return this->X == that.X && this->Y == that.Y;
  }

private:
  int X, Y;
};
```

Ключевое наблюдение: чтобы поддержать `sort`, `find`, размещение в `std::map`/`std::set`, достаточно определить только `operator<` (либо отдельный компаратор) — операторы "больше" и "равно" логически выводятся из одного "меньше": `a > b` эквивалентно `b < a`, а эквивалентность (не обязательно `operator==`) — это `!(a < b) && !(b < a)`.

```cpp
std::map<Point, int> mPnt;
Point p1(0, 1), p2(1, 0), p3(1, 1);
mPnt[p1] = 1;
mPnt[p2] = 2;
mPnt[p3] = 3;
mPnt[p3] = 4; // перезаписывает значение по p3, размер карты не растёт

if (p1 < p2) std::cout << "p1 < p2"; // работает благодаря operator<
```

Обратите внимание: если у типа-ключа `operator<` не определён вовсе (как в примере с `struct XY` без операторов сравнения), `std::map<XY, int>` попросту не скомпилируется — ошибка `binary '<': no operator found`.
