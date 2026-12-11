#pragma once

#include <QtCanvasPainter/QCanvasPainterItemRenderer>

#include "music_stand/Stroke.hpp"

class QCanvasPainter;
class QCanvasPainterItem;

namespace music_stand {
class AnnotationsManagerRenderer : public QCanvasPainterItemRenderer {
    Stroke stroke_;

    void synchronizeData (QCanvasPainterItem* item) override;

    void paint (QCanvasPainter* painter) override;
};
}  // namespace music_stand
