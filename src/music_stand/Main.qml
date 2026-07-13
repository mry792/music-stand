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

    PdfScrollablePageView {
        id: view
        anchors.fill: parent
        document: PdfDocument {
            id: document
            source: Qt.resolvedUrl(root.source)
            // onPasswordRequired: passwordDialog.open()
        }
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
