#pragma once

#include <QtCanvasPainter/QCanvasPainterItem>
#include <QtCore/QObject>
#include <QtCore/QPointF>
#include <QtCore/QtTypes>
#include <QtGui/QColor>
#include <QtQmlIntegration/QtQmlIntegration>

#include "music_stand/Annotations.hpp"

class QCanvasPainterItemRenderer;

namespace music_stand::qml {
class AnnotationsDocument;

class AnnotationsPageView : public QCanvasPainterItem {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(
        AnnotationsDocument* document
        REQUIRED
        READ document
        WRITE setDocument
        NOTIFY documentChanged
    )

    Q_PROPERTY(
        qsizetype currentPage
        REQUIRED
        READ currentPage
        WRITE setCurrentPage
        NOTIFY currentPageChanged
    )

  public:
    explicit AnnotationsPageView (QQuickItem* parent = nullptr);

    AnnotationsDocument* document () const;

    qsizetype currentPage () const;

    Annotations& annotations ();
    Annotations const& annotations () const;

    std::size_t first_dirty_idx () const {
        return first_dirty_idx_;
    }

    void first_dirty_idx (std::size_t value) {
        first_dirty_idx_ = value;
    }

  public slots:
    // NOTE: Slot arguments need to be fully qualified.
    void setDocument (music_stand::qml::AnnotationsDocument* document);

    void setCurrentPage (qsizetype value);

    void startStroke (QColor target_color);

    void finishStroke ();

    void addVertex (QPointF vertex);

  signals:
    void documentChanged ();

    void currentPageChanged ();

  private:
    AnnotationsDocument* document_ = nullptr;
    qsizetype current_page_ = 0u;
    std::size_t first_dirty_idx_ = 0u;

    QCanvasPainterItemRenderer* createItemRenderer () const override;

    bool setCurrentPage_noNotify (qsizetype value);
};
}  // namespace music_stand::qml
