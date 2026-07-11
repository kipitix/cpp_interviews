import QtQuick 2.12
import QtQuick.Controls 2.0
import QtQuick.Window 2.12

// Три уровня вложенности: main.qml -> Root.qml -> Sub.qml.
// Показывает две разные техники "пробросить" состояние вверх по дереву:
//   1) property alias  — значение просвечивает сквозь все уровни автоматически;
//   2) signal + handler — на каждом уровне нужен свой explicit проброс.
Window
{
    id: root
    visible: true
    width: 640
    height: 480
    title: qsTr("Alias chain example")

    signal write()

    // Читает состояние чекбокса из Sub через alias-цепочку Root.subChecked -> Sub.subChecked.
    property bool check: false

    Root
    {
        id: idRoot
        // Alias меняется мгновенно вслед за чекбоксом внутри Sub — этот
        // обработчик сработает без единой ручной передачи сигнала через Root.
        onSubCheckedChanged: root.write()
    }

    onWrite:
    {
        root.check = idRoot.subChecked
        console.log("check =", root.check, "| rootB (только внутри Root) =", idRoot.rootB)
    }
}
