#include "music_stand/AnnotationsRenderer.hpp"

#include <QtCanvasPainter/QCanvasPainter>

#include "music_stand/qml/AnnotationsPageView.hpp"

namespace music_stand {
// override
void AnnotationsRenderer::synchronizeData (QCanvasPainterItem* item) {
    auto& view = dynamic_cast<qml::AnnotationsPageView&>(*item);
    auto* annotations = view.annotations();
    if (annotations) {
        strokes_ = annotations->strokes;
    } else {
        strokes_.clear();
    }
}

// override
void AnnotationsRenderer::paint (QCanvasPainter* painter) {
    for (auto const& stroke : strokes_) {
        painter->setStrokeStyle(stroke.color);
        painter->stroke(stroke.path);
    }
}
} // namespace music_stand
