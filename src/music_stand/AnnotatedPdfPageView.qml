import QtQuick
import QtQuick.Pdf

Item {
    id: root

    required property PdfDocument pdfDocument;
    required property AnnotationsDocument annotationsDocument;

    property alias currentPage: listView.currentIndex

    Component {
        id: pageDelegate

        Item {
            required property int index

            z: pdfDocument.pageCount - index

            PdfPageImage {
                document: root.pdfDocument
                currentFrame: index
                asynchronous: true
                fillMode: Image.PreserveAspectFit
            }

            AnnotationsPageView {
                document: root.annotationsDocument
                currentPage: index
            }
        }
    }

    ListView {
        id: listView

        anchors.fill: parent
        orientation: Qt.Horizontal
        snapMode: ListView.SnapOneItem

        model: pdfDocument.pageCount
        delegate: pageDelegate
    }
}
