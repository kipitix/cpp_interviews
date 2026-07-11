# QML и C++: взаимодействие

## Четыре способа интеграции C++ с QML

```mermaid
flowchart TD
    A[C++ класс] -->|1. Subclassing QQuickItem| B[Свой визуальный QML-элемент]
    A -->|2. qmlRegisterType| C[Новый QML-тип]
    A -->|3. setContextProperty| D[Контекстное свойство, видно из QML]
    A -->|4. Доступ через дерево QML-объектов| E[rootObject -> обход по id/children]
```

1. **Наследование от `QQuickItem`** — пишем собственный визуальный (или невизуальный) QML-элемент на C++.
2. **Регистрация C++ типов в QML** через `qmlRegisterType<T>(...)` — класс становится доступен из QML как обычный тип, который можно инстанцировать декларативно.
3. **Регистрация контекстных свойств** через `rootContext()->setContextProperty(...)` — объект `QObject` становится доступен в QML под заданным именем, со всеми своими `Q_PROPERTY`/`Q_INVOKABLE`.
4. **Доступ к QML-объектам через дерево объектов** — все QML-объекты образуют древовидную иерархию, доступную через `rootObject()` и дальнейший обход по `id`/`objectName`/`children`.

## Вызов C++ из QML

### Через `Q_INVOKABLE`

```cpp
// main.cpp
engine->rootContext()->setContextProperty("cppMyQml", m_ClassDerivedFromQObject);
```

```cpp
// cpp.h
Q_INVOKABLE void sendParam(bool val);

// cpp.cpp
void MyClass::sendParam(bool val) { m_va = val; }
```

```qml
// MyQml.qml
cppMyQml.sendParam(true);
```

### Через `Q_PROPERTY`

Задаёт переменную, к которой одинаково имеют доступ и C++, и QML: C++ выставляет значение через `set`-метод, обе стороны читают через `get`. Макрос также автоматически определяет сигнал `somePropertyChanged`, которым C++-сторона уведомляет QML об изменении.

```cpp
class BackEnd : public QObject
{
  Q_OBJECT
  Q_PROPERTY(int someProperty READ getSomeProperty WRITE setSomeProperty NOTIFY somePropertyChanged)
public:
  int  getSomeProperty() const;
  void setSomeProperty(const int&);
signals:
  void somePropertyChanged();
private:
  int someProperty;
};
```

```cpp
qmlRegisterType<BackEnd>("io.qt.examples.backend", 1, 0, "BackEnd");
```

```qml
import io.qt.examples.backend 1.0

ApplicationWindow {
  BackEnd {
    id: backend
    someProperty: 10
    onSomePropertyChanged: {
      // реакция на изменение из C++
    }
  }
}
```

## Вызов QML из C++

### Через сигнал/слот и `Connections`

```cpp
// cpp.h
signals:
  void sigTest(QString sigString);

// cpp.cpp
QTimer::singleShot(10000, [=]() { emit sigTest("test"); });
```

```qml
// MyQml.qml
Connections {
    target: cppMyQml
    onSigTest: console.log(sigString);
}
```

### Через `QMetaObject::invokeMethod`

```qml
// MyItem.qml
function myQmlFunction(msg) {
  console.log("Got message:", msg)
  return "some return value"
}
```

```cpp
QQmlEngine engine;
QQmlComponent component(&engine, "MyItem.qml");
QObject* object = component.create();
QVariant returnedValue;
QMetaObject::invokeMethod(object, "myQmlFunction",
    Q_RETURN_ARG(QVariant, returnedValue),
    Q_ARG(QVariant, QVariant("Hello from C++")));
```

### Через дерево объектов (`rootObject()`)

Получив `rootObject()`, можно спускаться вглубь дерева QML-объектов по `id`/`objectName` и обращаться к их свойствам напрямую, без предварительной регистрации типа:

```cpp
QQuickView view(QUrl::fromLocalFile("MyItem.qml"));
QObject* item = view.rootObject();
```

### Через `QQmlProperty`

```qml
// MyItem.qml
Item { property int someNumber: 100 }
```

```cpp
QQmlProperty::read(object, "someNumber").toInt();
QQmlProperty::write(object, "someNumber", 5000);
// либо напрямую:
object->property("someNumber").toInt();
object->setProperty("someNumber", 100);
```

## Полный пример двусторонней связи (сигнал C++ → слот QML, слот C++ ← сигнал QML)

```cpp
// receiver.h
class Receiver : public QObject
{
  Q_OBJECT
public:
  explicit Receiver(QObject* parent = nullptr);
signals:
  void sendToQml(int count);
public slots:
  void receiveFromQml(int count);
};
```

```cpp
// main.cpp
QQmlApplicationEngine engine;
Receiver receiver;
engine.rootContext()->setContextProperty("receiver", &receiver);
engine.load(QUrl(QStringLiteral("qrc:///main.qml")));
receiver.sendToQml(43);
```

```qml
// main.qml
Window {
    Connections {
        target: receiver
        onSendToQml: console.log("Received in QML from C++: " + count)
    }
    MouseArea {
        anchors.fill: parent
        onClicked: receiver.receiveFromQml(42);
    }
}
```

## Model-View в QML

Готовые модели на стороне QML: `ListModel`, `VisualItemModel`, `XmlListModel`, `FolderListModel`, JavaScript-модели (обычные JS-массивы/объекты).

### C++-модели (`QAbstractItemModel` и наследники)

- `QAbstractTableModel` — данные как таблица (доступ по строке/столбцу).
- `QAbstractListModel` — данные как список, частный случай таблицы с одним столбцом.
- `QAbstractItemModel` — наиболее общая версия: каждый элемент может иметь дочерние элементы, тоже организованные в таблицу — так можно построить древовидную структуру.
- `QSortFilterProxyModel` — прокси между моделью и представлением: может скрывать элементы, менять порядок, влиять на чтение/запись без изменения основной модели.

Важное ограничение: представления **в самой QML** умеют отображать **только списки**. Через `VisualDataModel` можно перемещаться по древовидной структуре, но отображается всегда только текущий уровень. Если данные логически дерево, а показать их нужно в QML — либо используем `VisualDataModel`, либо пишем прокси-модель, превращающую дерево в список.

### Своя (кастомная) C++-модель

Для модели-списка — наследник `QAbstractListModel`, обязательные методы:

- `rowCount()` — число элементов;
- `data()` — данные конкретного элемента по роли;
- `roleNames()` — список именованных ролей, доступных делегату в QML (по умолчанию: `display`, `decoration`, `edit`, `toolTip`, `statusTip`, `whatsThis`);
- `setData()` — запись данных (если модель редактируемая).

Для модели-дерева — наследник `QAbstractItemModel`, дополнительно нужно определить:

- `parent()` — индекс родителя элемента;
- `index()` — индекс элемента по родителю, строке и столбцу.

Корневой элемент имеет невалидный индекс `QModelIndex()`.

## Alias-цепочки и проброс сигналов между вложенными QML-компонентами

Когда состояние нужно "поднять" из глубоко вложенного компонента наверх, есть два принципиально разных приёма — и их легко перепутать.

Три уровня вложенности: `main.qml` → `Root.qml` → `Sub.qml`, внутри `Sub.qml` — обычный `CheckBox`. Полный код — [`../../src/qt/qml_alias_chain/`](../../src/qt/qml_alias_chain/).

```mermaid
flowchart TD
    subgraph SubQml["Sub.qml"]
      CheckBox["CheckBox.checked"]
    end
    subgraph RootQml["Root.qml"]
      RootB["property bool rootB (локальное, наружу не видно)"]
    end
    subgraph MainQml["main.qml"]
      Check["property bool check"]
    end

    CheckBox -- "alias subChecked: idCheck.checked — просвечивает мгновенно" --> RootQml
    RootQml -- "alias subChecked: idSub.subChecked — просвечивает мгновенно" --> MainQml

    CheckBox -. "signal test(bool) — нужен явный onTest на каждом уровне" .-> RootB
```

**`property alias`** — самый короткий путь: `property alias subChecked: idSub.subChecked` в `Root.qml` делает так, что чтение/запись `subChecked` снаружи `Root` — это чтение/запись того самого свойства `idCheck.checked` внутри `Sub`, без промежуточного состояния. Если такой alias объявлен на каждом уровне цепочки, значение "просвечивает" насквозь, а `onSubCheckedChanged` в `main.qml` сработает автоматически при изменении чекбокса на самом нижнем уровне — ни один промежуточный компонент не должен ничего специально пробрасывать.

```qml
// Sub.qml
property alias subChecked: idCheck.checked
// Root.qml
property alias subChecked: idSub.subChecked
// main.qml слушает готовое, уже "просвеченное" значение:
onSubCheckedChanged: root.write()
```

**`signal` + обработчик** — обратный случай: обычное свойство (`property bool rootB` в примере) *не* пробрасывается автоматически. Чтобы Root вообще узнал об изменении внутри Sub, `Sub.qml` обязан явно объявить и вызвать сигнал (`signal test(bool b)`), а `Root.qml` — явно подписаться на него (`onTest: idRoot.rootB = b`). Если этот шаг пропустить хотя бы на одном уровне — цепочка обрывается, и `rootB` навсегда останется устаревшим.

Итого: **alias — для данных, которые должны быть всегда синхронны и видны наружу**; **сигнал — для разовых событий или когда каждый уровень должен что-то сделать в ответ (а не просто ретранслировать значение)**. Смешение подходов (алиасить то, что задумано как локальное состояние компонента) обычно и есть источник бага "родитель не видит изменения у ребёнка".

## Как нарисовать круг в QML

1. `Rectangle` с радиусом, равным половине ширины: `Rectangle { width: 10; height: width; radius: width/2 }`.
2. `Canvas` + `Context2D`, рисование по точкам: `ctx.arc(...)`.
3. `Shapes` (`ShapePath` + `PathArc`, Qt 5.10+).
4. Наследование от `QQuickPaintedItem` на C++ и переопределение `paint(QPainter*)`.
5. QML Scene Graph API (более низкоуровневый и производительный путь, чем `QQuickPaintedItem`).
6. Средствами OpenGL напрямую.

## Qt для WebAssembly

Компиляция Qt/QML-приложения в WebAssembly для запуска в браузере без плагинов.

Настройка (Linux):

1. Установить Emscripten SDK фиксированной версии (например, `sdk-1.38.30-64bit` — рекомендуется не экспериментировать с другими версиями из-за известных проблем совместимости):

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install sdk-1.38.30-64bit
./emsdk activate --embedded sdk-1.38.30-64bit
source emsdk_env.sh   # обязательно перезапускать в каждом новом терминале
```

2. Установить сборку Qt for WebAssembly через онлайн-инсталлятор Qt или Qt Maintenance Tool.

Сборка и запуск:

```bash
cd /path-to-project
mkdir build && cd build
/path-to-qt/5.13.2/wasm_32/bin/qmake ..
make
emrun --browser=firefox *.html   # локальный веб-сервер + запуск в браузере
```

Результат сборки — файл `projectname.html`, который нужно раздавать через веб-сервер (любой, включая встроенный в Emscripten `emrun`).
