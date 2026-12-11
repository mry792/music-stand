import QtQuick
import QtQuick.Controls
import QtQuick.Pdf

ApplicationWindow {
    id: root

    required property url source

    width: 800
    height: 600
    color: "lightgrey"
    visible: true

    AnnotationsDocument {
        id: annotationsDocument
    }

    header: HeaderToolBar {
        id: header
    }

    footer: FooterToolBar {
        id: footer

        currentPage: view.currentPage
        pageCount: document.pageCount

        onSelectPage: page => view.currentPage = page
    }

    AnnotatedPdfPageView {
        id: view

        anchors.fill: parent

        pdfDocument: PdfDocument {
            id: document
            source: Qt.resolvedUrl(root.source)
            // onPasswordRequired: passwordDialog.open()
        }

        annotationsDocument: annotationsDocument
    }

    AnnotationsManager{
        id: canvas
        anchors.fill: parent

        document: annotationsDocument
        currentPage: view.currentPage

        PointHandler {
            id: penToolHandler

            target: canvas

            onActiveChanged: {
                if (active) {
                    canvas.startStroke(header.paintColor)
                } else {
                    canvas.finishStroke()
                }
            }

            onPointChanged: {
                if (active) {
                    canvas.addVertex(penToolHandler.point.position)
                }
            }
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
