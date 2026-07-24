import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ToolBar {
    id: root

    property color paintColor: "#33B5E5"

    height: layout.implicitHeight

    Row{
        id: layout

        anchors.fill: parent

        Repeater {
            model: ["#33B5E5", "#99CC00", "#FFBB33", "#FF4444"]
            ColorSquare {
                color: modelData
                active: root.paintColor === color
                onClicked: root.paintColor = color
            }
        }
    }
}
