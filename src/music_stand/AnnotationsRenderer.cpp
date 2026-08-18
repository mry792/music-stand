#include "music_stand/AnnotationsRenderer.hpp"

#include "music_stand/AnnotationsCanvas.hpp"

namespace music_stand {
// override
void AnnotationsRenderer::synchronizeData (QCanvasPainterItem* item) {
    auto& canvas = dynamic_cast<AnnotationsCanvas&>(*item);
    strokes_ = canvas.strokes();
}

// override
void AnnotationsRenderer::paint (QCanvasPainter* painter) {
    for (auto const& stroke : strokes_) {
        painter->setStrokeStyle(stroke.color);
        painter->stroke(stroke.path);
    }
}
}  // namespace music_stand
