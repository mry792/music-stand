#include "music_stand/AnnotationsCanvas.hpp"

#include <algorithm>
#include <stdexcept>

#include <QtGui/QColor>

#include "music_stand/AnnotationsRenderer.hpp"

namespace music_stand {
AnnotationsCanvas::AnnotationsCanvas (QQuickItem* parent)
      : QCanvasPainterItem(parent) {
    QColor clear{0, 0, 0, 0};
    setAlphaBlending(true);
    setFillColor(clear);
}

void AnnotationsCanvas::startStroke (QColor target_color) {
    strokes_.push_back(Stroke{target_color, {}});
}

void AnnotationsCanvas::finishStroke () {
    // No-op.
}

void AnnotationsCanvas::addVertex (QPointF vertex) {
    if (strokes_.empty()) {
        throw std::runtime_error{
            "Attempt to add vertex when there is no active stroke.",
        };
    }

    auto& active_path = strokes_.back().path;
    if (active_path.isEmpty()) {
        active_path.moveTo(vertex);
    } else {
        active_path.lineTo(vertex);
        update();
    }

    first_dirty_idx_ = std::min(
        first_dirty_idx_,
        strokes_.size() - 1
    );
}

// override
QCanvasPainterItemRenderer* AnnotationsCanvas::createItemRenderer () const {
    return new AnnotationsRenderer{};
}
}  // namespace music_stand
