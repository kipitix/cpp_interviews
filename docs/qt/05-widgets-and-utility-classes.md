# Практические заметки по классам Qt

## `QString` — краткий гид

```cpp
QString s("1234567890");
s = s.mid(3, s.length() - 3); // всё, начиная с индекса 3
s = s.left(3);                 // первые 3 символа
s = s.right(3);                // последние 3 символа
```

### `arg()` в цикле

```cpp
QString str;

// Вариант 1: последовательные .arg() без явного номера — заполняются по порядку появления %N
str = "some %5987%239 random %66 text";
for (int i = 0; i < 3; ++i)
  str = str.arg(QString::number((i + 1) * 10));
  // "some 1020 random 30 text"

// Вариант 2: явно собираем номер плейсхолдера строкой
str = "some %1 random %2 text %3 a %3 b %1 c %2 d finish";
for (int i = 0; i < 3; ++i)
{
  QString argNum = "%" + QString::number(i + 1);
  str = str.arg(argNum).arg(QString::number((i + 1) * 10));
  // "some 10 random 20 text 30 a 30 b 10 c 20 d finish"
}
```

### `QStringList` вместо цепочки `.arg()`

```cpp
QStringList listProxy;
listProxy << "Z" << "X" << "Y";

QString funcProxy = "a'%1'b'%2'c'%3'";
for (int i = 0; i < listProxy.size(); ++i)
  funcProxy.replace(QString("%%1").arg(i + 1), listProxy.at(i));
// a'Z'b'X'c'Y'
```

### `list[i]` vs `list.at(i)`

`list.at(i)` быстрее `list[i]`, потому что никогда не вызывает глубокое копирование (`deep copy` / detach) контейнера — в отличие от неконстантного `operator[]`, который может инициировать copy-on-write detach, если контейнер разделяет данные с другой копией.

## `tr()` и проблема "кракозябр"

Проблема: вместо переведённого текста на экране появляются `????` — типично при переводе с английского на язык с не-ASCII алфавитом.

```cpp
setText(QCoreApplication::translate("Text", text.toLocal8Bit())); // ИСТОЧНИК ПРОБЛЕМЫ
```

Причина — `toLocal8Bit()` кодирует строку в локальную (платформенную) кодировку, которая не обязательно совпадает с кодировкой перевода. Решение — использовать `toUtf8()` вместо `toLocal8Bit()`.

Для интернационализации приложения нужно:
- обернуть все строки, показываемые пользователю, в статический метод `tr()` класса `QObject` (включая обозначения валют и клавиш-акселераторов);
- установить подходящий текстовый кодек.

## `QMessageBox`

**Плохо** — создавать объект `QMessageBox` вручную ради простого уведомления:

```cpp
QMessageBox msg;
msg.setWindowTitle(tr("Invalid variable value"));
msg.setText(tr("Unable to convert Variant value to int state"));
msg.exec();
```

**Хорошо** — использовать готовые статические методы под конкретный тип сообщения:

```cpp
QMessageBox::warning(nullptr, "Warning", "Macros recording wasn't stopped!\nStop recording the macros and try again.", "Ok");
QMessageBox::critical(this, "Error", error);
QMessageBox::about(this, tr("About program"), aboutMessage);
```

## `QFile`: корректная обработка ошибок

```cpp
QFile fl(flName);
QString error;
if (fl.exists())
{
  if (fl.open(QIODevice::ReadOnly))
  {
    QByteArray block = fl.read(10);
    fl.close();
  }
  else
  {
    error = QString("File: %1 Error: %2").arg(flName).arg(fl.errorString());
  }
}
else
{
  error = "File does not exist";
}
```

Не полагайтесь только на возврат `open()` — `errorString()` даёт содержательное сообщение (permission denied, файл занят другим процессом и т.п.).

## Создание временных `QDir`/`QFile` для отладки

```cpp
QDateTime dt = QDateTime::currentDateTime();
QDir dr;
dr.mkdir("C:/Users/Public/test/" + dt.toString("dd-MM-yyyy-hh-mm-ss-z"));
```

Дописать в файл с уникальным именем на основе времени:

```cpp
void writeStrToFile(QString text, QString fileName)
{
  QFile scriptFile(fileName);
  if (scriptFile.open(QIODevice::ReadWrite))
  {
    QTextStream outputStream(&scriptFile);
    QString code = text.append("\n");
    outputStream.seek(outputStream.readAll().size()); // переместиться в конец перед записью
    outputStream << code;
    scriptFile.close();
  }
}
```

## Отладочный дамп в файл

```cpp
QFile file(filename);
file.open(QIODevice::WriteOnly);
QTextStream out(&file);
out << "Thomas M. Disch: " << 334 << endl;
file.close();
```

## `QScroller` — нестандартное поведение прокрутки

```cpp
#include <QTreeView>
#include <QScroller>
#include <QScrollerProperties>

template <class H>
void setTableScrollerNonDragableProperties(H* table)
{
  QScroller* scrol = QScroller::scroller(table);

  // По умолчанию быстрый флик приводит к "overshoot" — таблица уезжает
  // за пределы данных и потом возвращается назад. Отключаем это поведение:
  QScrollerProperties scrprop;
  QVariant overshootPolicy = QVariant::fromValue(QScrollerProperties::OvershootAlwaysOff);
  scrprop.setScrollMetric(QScrollerProperties::VerticalOvershootPolicy, overshootPolicy);
  scrprop.setScrollMetric(QScrollerProperties::HorizontalOvershootPolicy, overshootPolicy);
  scrprop.setScrollMetric(QScrollerProperties::DragStartDistance, 0.001);

  scrol->setScrollerProperties(scrprop);
  scrol->grabGesture(table, QScroller::LeftMouseButtonGesture);
}
```

## `QJSEngine` и владение объектами

```cpp
QJSEngine scriptEngine(this);
QJSValue svApi = scriptEngine.newQObject(this);
scriptEngine.globalObject().setProperty("api", svApi);

// Все C++-объекты, переданные в QJSEngine/QQmlEngine, по умолчанию будут
// уничтожены самим движком — без этой строки деструктор объекта может
// вызваться дважды: и владельцем на C++-стороне, и движком скриптов.
QQmlEngine::setObjectOwnership(this, QQmlEngine::CppOwnership);
```

## Соответствия Qt-типов и STL/стандартных функций

Часто на собеседовании спрашивают, чем заменить Qt-контейнер/функцию в чистом C++ (или наоборот, зачем нужен Qt-эквивалент, если есть STL):

```cpp
#include <vector>
#include <algorithm>

template <class T>
bool containsForStdVector(std::vector<T>& v, T value)
{
  // Qt: v.contains(value)
  return std::find(v.begin(), v.end(), value) != v.end();
}
```

Типичные соответствия: `QVector`/`QList` ↔ `std::vector`, `QString` ↔ `std::string` (+ `QStringList` ↔ `std::vector<std::string>`), `QMap` ↔ `std::map`, `QHash` ↔ `std::unordered_map`, `QSharedPointer` ↔ `std::shared_ptr`, `QScopedPointer` ↔ `std::unique_ptr` (без переноса владения в старых версиях).

Генерация UUID без Qt (`QUuid`), средствами `<random>`:

```cpp
#include <random>
#include <sstream>

unsigned int random_char()
{
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dis(0, 255);
  return dis(gen);
}

std::string generate_hex(unsigned int len)
{
  std::stringstream ss;
  for (unsigned int i = 0; i < len; i++)
  {
    std::stringstream hexstream;
    hexstream << std::hex << random_char();
    auto hex = hexstream.str();
    ss << (hex.length() < 2 ? '0' + hex : hex);
  }
  return ss.str();
}

std::string uuidStdGenerate()
{
  std::string uuid = generate_hex(16);
  std::transform(uuid.begin(), uuid.end(), uuid.begin(), ::toupper);
  return uuid;
}
```
