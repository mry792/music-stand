import QtQuick

Rectangle {
    id: root

    property bool active: false

    signal clicked()

    width: 50
    height: 50

    border {
        color: "darkgrey"
        width: active ? 4 : 0
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.clicked()
    }
}
