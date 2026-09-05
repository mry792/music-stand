#include "music_stand/qml/AnnotationsRenderer.hpp"

#include <algorithm>

#include "music_stand/qml/AnnotationsPageView.hpp"

namespace music_stand::qml {
// override
void AnnotationsRenderer::synchronizeData (QCanvasPainterItem* item) {
    auto& view = dynamic_cast<AnnotationsPageView&>(*item);

    auto const& src_strokes = view.annotations().strokes;

    strokes_.reserve(src_strokes.capacity());
    strokes_.resize(src_strokes.size());

    std::copy(
        src_strokes.begin() + view.first_dirty_idx(),
        src_strokes.end(),
        strokes_.begin() + view.first_dirty_idx()
    );

    view.first_dirty_idx(strokes_.size());
}

// override
void AnnotationsRenderer::paint (QCanvasPainter* painter) {
    for (auto const& stroke : strokes_) {
        painter->setStrokeStyle(stroke.color);
        painter->stroke(stroke.path);
    }
}
}  // namespace music_stand::qml
