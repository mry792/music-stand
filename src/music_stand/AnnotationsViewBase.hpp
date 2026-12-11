#pragma once

#include <QtCanvasPainter/QCanvasPainterItem>
#include <QtCore/QObject>

namespace music_stand {
class AnnotationsViewBase : public QCanvasPainterItem {
    Q_OBJECT

  public:
    explicit AnnotationsViewBase (QQuickItem* parent = nullptr);
};
}  // namespace music_stand
