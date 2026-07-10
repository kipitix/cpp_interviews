# Код-ревью и микрооптимизации

## Кейс: до и после ревью — `data()` в модели Qt

**До ревью** — множественные `return` внутри `switch`, из-за чего дублируется структура и легко забыть `break`:

```cpp
QVariant StationScheduleTableModel::data(const QModelIndex& index, int role) const
{
  if (index.isValid())
  {
    int irow = index.row();
    int cnt = _itemsShown.count();
    if (irow < 0 || irow >= cnt) return QVariant();

    const StationScheduleInfo& item = _itemsShown[irow];
    switch (role)
    {
      case TrainNumberRole:
        if (irow % _distanceNum == 0) return item.trainNum();
        break;
      case StationIdRole:    return item.stationId();
      case StationNameRole:  return item.stationName();
      case ArivalTimeRole:   return item.arivalTimeString();
      case DepartureTimeRole:return item.departureTimeString();
      default: return QVariant();
    }
  }
  return QVariant();
}
```

**После ревью** — единая точка выхода через локальную переменную `result`, `switch` заполняет её и завершается `break`:

```cpp
QVariant StationScheduleTableModel::data(const QModelIndex& index, int role) const
{
  QVariant result;
  if (index.isValid())
  {
    int irow = index.row();
    int cnt = _itemsShown.count();
    if (irow < 0 || irow >= cnt) return QVariant();

    const StationScheduleInfo& item = _itemsShown[irow];
    switch (role)
    {
      case TrainNumberRole:
        if (irow % _distanceNum == 0) result = item.trainNum();
        break;
      case StationIdRole:     result = item.stationId();     break;
      case StationNameRole:   result = item.stationName();   break;
      case ArivalTimeRole:    result = item.arivalTimeString();  break;
      case DepartureTimeRole: result = item.departureTimeString(); break;
      default: break;
    }
  }
  return result;
}
```

Плюсы второго варианта: единственная точка выхода упрощает добавление общей постобработки (логирование, метрики) и снижает риск забыть `break` при добавлении новых `case`.

## `for`: кэшировать размер контейнера в цикле

Пересчитывать `vec.size()` на каждой итерации не всегда нужно — если тело цикла точно не меняет размер контейнера, можно вычислить границу один раз:

```cpp
// Работает, но пересчитывает vec.size() каждую итерацию
for (int i = 0; i < vec.size(); ++i) { int b = vec[i]; }

// Микрооптимизация — размер вычислен один раз
for (int i = 0, ilen = vec.size(); i < ilen; ++i) { int b = vec[i]; }
```

Важно: применимо только тогда, когда тело цикла гарантированно не меняет размер контейнера — иначе поведение изменится.

## `operator<` для составного ключа: несколько версий одной идеи

**Рабочий, но плохо читаемый вариант** — вложенные `if`/`else`:

```cpp
bool compareFunc(const Param& lhs, const Param& rhs)
{
  bool res = false;
  if (lhs.param_1 < rhs.param_1) { res = true; }
  else if (lhs.param_1 == rhs.param_1)
  {
    if (lhs.param_2 < rhs.param_2) { res = true; }
    else if (lhs.param_2 == rhs.param_2)
    {
      res = lhs.param_N < rhs.param_N; // ...и так до param_N
    }
  }
  return res;
}
```

**Лучше** — цикл по полям, если они лежат в единообразном контейнере/массиве:

```cpp
bool compareFunc(const Param& lhs, const Param& rhs)
{
  for (int i = 0, ilen = lhs.size(); i < ilen; i++)
  {
    if (lhsStr[i] < rhsStr[i]) return true;
    if (lhsStr[i] != rhsStr[i]) return false;
  }
  return false;
}
```

**Ещё компактнее** — один `return` вместо `break`/флага:

```cpp
bool compareFunc(const Param& lhs, const Param& rhs)
{
  for (int i = 0, ilen = lhsStr.size(); i < ilen; i++)
  {
    if (lhsStr[i] == rhsStr[i]) continue;
    return lhsStr[i] < rhsStr[i];
  }
  return false;
}
```

Смысл эволюции — уйти от ручного дублирования сравнений по каждому полю к единообразному циклу, который проще расширять и проверять на корректность.

## `mutable` в связке с константными геттерами

Разобрано подробно в [04-keywords-and-qualifiers.md](04-keywords-and-qualifiers.md#mutable) — практический пример: `mutable QMutex` внутри `const`-метода, читающего состояние класса под блокировкой.

## Инициализация через список инициализации конструктора

Список инициализации — не стилистическая прихоть, а во многих случаях единственный способ корректно инициализировать поле:

```cpp
// Плохо: const-поле нельзя присвоить в теле конструктора, ссылку — тоже нельзя переприсвоить
class MyClass
{
public:
  MyClass(int a, double d, SubClass& s)
  {
    _a = a;
    _d = 0.1;  // ОШИБКА КОМПИЛЯЦИИ: _d — const, повторное присваивание запрещено
    _s = s;    // если _s — ссылка, это не переприсваивание ссылки, а присваивание значения через неё
  }
private:
  int _a;
  const double _d;
  SubClass _s;
};
```

```cpp
// Хорошо: список инициализации
class MyClass
{
public:
  MyClass(int a, double d, SubClass& s) : _a(a), _d(0.1), _s(s) {}
private:
  int _a;
  const double _d;
  SubClass _s;
};
```

Причины предпочитать список инициализации:

- меньше кода в теле конструктора;
- `const`-поля и поля-ссылки **обязаны** быть проинициализированы именно в списке инициализации — присвоить им значение в теле конструктора для ссылок физически означает не то, что кажется (запись через ссылку, а не её "переброс"), а для `const`-полей и вовсе не скомпилируется.

## Категории типичных runtime-проблем

- access violation (обращение по невалидному адресу);
- деление на ноль;
- выход за границы массива/памяти (out of range).

## Лямбды: варианты захвата

```cpp
[=](float a, float b)  { return std::abs(a) < std::abs(b); }  // всё по значению (копия)
[](float a, float b)   { return std::abs(a) < std::abs(b); }  // без захвата
[&](float a, float b)  { return std::abs(a) < std::abs(b); }  // всё по ссылке
[this](float a, float b) { return std::abs(a) < std::abs(b); } // захват this — доступ к членам класса
```

Захват по ссылке (`[&]`) — потенциальный источник висячих ссылок, если лямбда переживёт захваченные объекты (например, при асинхронном вызове). Захват по значению (`[=]`) безопаснее по времени жизни, но платит копированием.
