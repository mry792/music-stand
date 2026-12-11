#pragma once

#include <optional>

#include <QtCanvasPainter/QCanvasPainterItem>
#include <QtCore/QObject>
#include <QtCore/QPointF>
#include <QtCore/QtTypes>
#include <QtGui/QColor>
#include <QtQmlIntegration/QtQmlIntegration>

#include "music_stand/Annotations.hpp"
#include "music_stand/AnnotationsViewBase.hpp"

class QCanvasPainterItemRenderer;

namespace music_stand::qml {
class AnnotationsDocument;

class AnnotationsPageView : public AnnotationsViewBase {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(
        AnnotationsDocument* document
        REQUIRED
        MEMBER document_
        NOTIFY documentChanged
    )

    Q_PROPERTY(
        qsizetype currentPage
        REQUIRED
        MEMBER current_page_
        NOTIFY currentPageChanged
    )

  public:
    AnnotationsPageView (QQuickItem* parent = nullptr);

    Annotations const* annotations () const;

  signals:
    void documentChanged ();

    void currentPageChanged ();

  private:
    AnnotationsDocument* document_ = nullptr;
    std::optional<QMetaObject::Connection> update_conn_;

    qsizetype current_page_ = 0u;

    QCanvasPainterItemRenderer* createItemRenderer () const override;

    void on_document_changed_ ();
    void on_annotations_changed_ (qsizetype page_idx);
};
}  // namespace music_stand::qml
