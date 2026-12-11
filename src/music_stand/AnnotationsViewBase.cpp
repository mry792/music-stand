#include "music_stand/AnnotationsViewBase.hpp"

#include <QtGui/QColor>

namespace music_stand {
AnnotationsViewBase::AnnotationsViewBase (QQuickItem* parent)
      : QCanvasPainterItem{parent} {
    QColor clear{0, 0, 0, 0};
    setAlphaBlending(true);
    setFillColor(clear);
}
}  // namespace music_stand
