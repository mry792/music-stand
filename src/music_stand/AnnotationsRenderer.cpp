#include "music_stand/AnnotationsRenderer.hpp"

#include <algorithm>

#include "music_stand/AnnotationsCanvas.hpp"

namespace music_stand {
// override
void AnnotationsRenderer::synchronizeData (QCanvasPainterItem* item) {
    auto& canvas = dynamic_cast<AnnotationsCanvas&>(*item);

    auto const& cstk = canvas.strokes();

    strokes_.reserve(cstk.capacity());
    strokes_.resize(cstk.size());

    std::copy(
        cstk.begin() + canvas.first_dirty_idx(),
        cstk.end(),
        strokes_.begin() + canvas.first_dirty_idx()
    );

    canvas.first_dirty_idx(strokes_.size());
}

// override
void AnnotationsRenderer::paint (QCanvasPainter* painter) {
    for (auto const& stroke : strokes_) {
        painter->setStrokeStyle(stroke.color);
        painter->stroke(stroke.path);
    }
}
}  // namespace music_stand
