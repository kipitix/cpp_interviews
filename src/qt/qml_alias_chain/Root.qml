import QtQuick 2.12
import QtQuick.Controls 2.0

Item
{
    id: idRoot
    anchors.fill: parent

    // Alias "просвечивает" насквозь: любой, кто слушает subCheckedChanged
    // здесь, реагирует на изменение чекбокса внутри Sub напрямую.
    property alias subChecked: idSub.subChecked

    // В отличие от alias, это обычное свойство — видно только внутри Root,
    // наружу (в main.qml) само по себе не пробрасывается.
    property bool rootB: false

    Sub
    {
        id: idSub
        anchors.fill: parent

        // Ручной проброс сигнала: Root обязан явно подписаться на test(),
        // иначе изменение останется незамеченным на этом уровне.
        onTest: idRoot.rootB = b
    }
}
