import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ToolBar {
    id: root
    height: footerRow.implicitHeight

    // Current page is 0-indexed.
    required property int currentPage
    required property int pageCount

    signal selectPage(int page)

    RowLayout {
        id: footerRow
        anchors.fill: parent

        // Spacer to keep buttons bellow fully right-aligned.
        //
        // NOTE: Adding `Layout.alignment: Qt.AlignRight` to the layout's
        // children does shift them rightward but the width of all but the
        // right-most item is extended to fill the whole RowLayout.
        Item { Layout.fillWidth: true }

        /**
         * navigation
         */

        ToolButton {
            action: Action {
                icon.source: "qrc:/music-stand/resources/menu-left-fill-svgrepo-com.svg"
                enabled: root.currentPage > 0
                onTriggered: root.selectPage(root.currentPage - 1)
            }

            ToolTip.visible: enabled && hovered
            ToolTip.delay: 2000
            ToolTip.text: "previous page"
        }

        SpinBox {
            editable: true

            from: 1
            to: root.pageCount
            value: root.currentPage + 1  // Display is 1-indexed
            onValueModified: root.selectPage(value - 1)

            Shortcut {
                sequence: StandardKey.MoveToPreviousPage
                onActivated: root.selectPage(root.currentPage - 1)
            }
            Shortcut {
                sequence: StandardKey.MoveToNextPage
                onActivated: root.selectPage(root.currentPage + 1)
            }
        }

        ToolButton {
            action: Action {
                icon.source: "qrc:/music-stand/resources/menu-right-fill-svgrepo-com.svg"
                enabled: root.currentPage < root.pageCount - 1
                onTriggered: root.selectPage(root.currentPage + 1)
            }

            ToolTip.visible: enabled && hovered
            ToolTip.delay: 2000
            ToolTip.text: "next page"
        }
    }
}
