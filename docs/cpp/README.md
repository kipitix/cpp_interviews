# C++: методичка по подготовке к собеседованиям

Материал сгруппирован по темам, от основ языка к более специфичным областям (Windows, БД, паттерны, алгоритмические задачи). Каждый файл можно читать независимо, но порядок ниже — рекомендованный, от простого к сложному.

1. [Основы языка: C++ как надстройка над C](01-core-language.md) — разница C/C++, приведения типов, `extern "C"`.
2. [Классы, объекты, полиморфизм](02-classes-and-oop.md) — правило пяти, `explicit`, vtable, виртуальные вызовы в конструкторе/деструкторе, исключения в конструкторе/деструкторе.
3. [Категории значений и семантика перемещения](03-value-categories-and-move-semantics.md) — lvalue/rvalue, `std::move`, `std::forward`, склейка ссылок, `decltype`, `constexpr`.
4. [Квалификаторы: `const`, `volatile`, `mutable`, `static`, `inline`](04-keywords-and-qualifiers.md).
5. [Управление памятью: умные указатели и аллокаторы](05-memory-and-smart-pointers.md) — `unique_ptr`/`shared_ptr`/`weak_ptr`, `make_shared`, SOO.
6. [Контейнеры и алгоритмы STL](06-stl-containers-and-algorithms.md) — `map` vs `unordered_map`, идиома erase-remove.
7. [Многопоточность и синхронизация](07-concurrency-and-synchronization.md) — `mutex`/`lock_guard`/`unique_lock`, deadlock, `condition_variable`.
8. [Windows: объекты ядра, память процесса, отладка](08-windows-internals.md) — мьютексы/семафоры/события как объекты ядра, WinDBG, COM.
9. [Ввод-вывод и ОС](09-io-and-os.md) — блокирующий/асинхронный I/O, `epoll`/`kqueue`, SIMD.
10. [Паттерны проектирования](10-design-patterns.md) — Singleton (все вариации), Observer, MVC/MVP/MVVM.
11. [Типовые алгоритмические задачи](11-algorithms-and-coding-problems.md) — сортировки, бинарный поиск, обнаружение цикла в списке, `switch` по строке.
12. [Структуры данных для поиска](12-databases-and-data-structures.md) — деревья, хеш-таблицы, фильтр Блума, индексы БД.
13. [Код-ревью и микрооптимизации](13-code-review-and-optimization.md) — разбор реальных примеров "до/после".

Готовые исходники к некоторым задачам — в [`../../src/`](../../src/).
