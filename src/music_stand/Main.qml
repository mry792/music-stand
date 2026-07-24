import QtQuick
import QtQuick.Controls
import QtQuick.Pdf

ApplicationWindow {
    id: root
    width: 800
    height: 600
    color: "lightgrey"
    visible: true

    required property url source

    HeaderToolBar {
        id: header
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
    }

    PdfScrollablePageView {
        id: view

        anchors {
            top: header.bottom
            bottom: footer.top
            left: parent.left
            right: parent.right
        }

        document: PdfDocument {
            id: document
            source: Qt.resolvedUrl(root.source)
            // onPasswordRequired: passwordDialog.open()
        }
    }

    FooterToolBar {
        id: footer
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        currentPage: view.currentPage + 1
        pageCount: document.pageCount

        onSelectPage: page => view.goToPage(page - 1)
    }

    Dialog {
        id: errorDialog
        title: "Error loading " + document.source
        standardButtons: Dialog.Close
        modal: true
        closePolicy: Popup.CloseOnEscape

        anchors.centerIn: parent
        width: 300
        visible: document.status === PdfDocument.Error

        contentItem: Label {
            id: errorField
            text: document.error
        }
    }
}
