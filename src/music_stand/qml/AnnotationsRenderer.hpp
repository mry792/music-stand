#pragma once

#include <vector>

#include <QtCanvasPainter/QCanvasPainterItemRenderer>
#include <QtCore/QObject>

#include "music_stand/Stroke.hpp"

class QCanvasPainter;

namespace music_stand::qml {
class AnnotationsRenderer : public QCanvasPainterItemRenderer {
  private:
    std::vector<Stroke> strokes_;

    void synchronizeData (QCanvasPainterItem* item) override;

    void paint (QCanvasPainter* painter) override;
};
}  // namespace music_stand::qml
