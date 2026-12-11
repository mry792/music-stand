#pragma once

#include <vector>

#include <QtCanvasPainter/QCanvasPainterItemRenderer>

#include "music_stand/Stroke.hpp"

class QCanvasPainter;
class QCanvasPainterItem;

namespace music_stand {
class AnnotationsRenderer : public QCanvasPainterItemRenderer {
  public:
    std::vector<Stroke> strokes_;

    void synchronizeData (QCanvasPainterItem* item) override;

    void paint (QCanvasPainter* painter) override;
};
}  // namespace music_stand
