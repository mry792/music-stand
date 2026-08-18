#pragma once

#include <vector>

#include <QtCanvasPainter/QCanvasPainterItem>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QPointF>
#include <QtGui/QColor>
#include <QtQml/QQmlEngine>

#include "music_stand/Stroke.hpp"

class QCanvasPainterItemRenderer;

namespace music_stand {
class AnnotationsCanvas : public QCanvasPainterItem {
    Q_OBJECT
    QML_ELEMENT

  public:
    AnnotationsCanvas (QQuickItem* parent = nullptr);

    std::vector<Stroke> const& strokes() const {
        return strokes_;
    }

  public slots:
    void startStroke (QColor target_color);

    void finishStroke ();

    void addVertex (QPointF vertex);

  private:
    std::vector<Stroke> strokes_;

    QCanvasPainterItemRenderer* createItemRenderer () const override;
};
}  // namespace music_stand
