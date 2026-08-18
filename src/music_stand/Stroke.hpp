#pragma once

#include <QtCanvasPainter/QCanvasPath>
#include <QtGui/QColor>

namespace music_stand {
struct Stroke {
    QColor color;
    QCanvasPath path;
};
}  // namespace music_stand
