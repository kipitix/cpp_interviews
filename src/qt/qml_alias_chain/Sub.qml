import QtQuick 2.12
import QtQuick.Controls 2.0

Item
{
    id: idSub
    anchors.fill: parent

    signal test(bool b)

    // Свойство самого нижнего уровня, которое затем алиасится в Root.
    property alias subChecked: idCheck.checked

    CheckBox
    {
        id: idCheck

        onCheckedChanged: idSub.test(!idCheck.checked)
    }
}
