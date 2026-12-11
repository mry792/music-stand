#pragma once

#include <QtCore/QObject>
#include <QtCore/QPointF>
#include <QtCore/QtTypes>
#include <QtGui/QColor>
#include <QtQmlIntegration/QtQmlIntegration>

#include "music_stand/AnnotationsViewBase.hpp"
#include "music_stand/Stroke.hpp"

class QCanvasPainterItemRenderer;
class QQuickItem;

namespace music_stand::qml {
class AnnotationsDocument;

class AnnotationsManager : public AnnotationsViewBase {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(AnnotationsDocument* document    REQUIRED MEMBER document_)
    Q_PROPERTY(qsizetype            currentPage REQUIRED MEMBER current_page_)

  public:
    using AnnotationsViewBase::AnnotationsViewBase;

    std::optional<Stroke> const& active_stroke () const;

  public slots:
    void startStroke (QColor target_color);

    void finishStroke ();

    void addVertex (QPointF vertex);

  private:
    AnnotationsDocument* document_ = nullptr;
    qsizetype current_page_ = 0l;
    std::optional<Stroke> active_stroke_;

    QCanvasPainterItemRenderer* createItemRenderer () const override;
};
}  // namespace music_stand::qml
