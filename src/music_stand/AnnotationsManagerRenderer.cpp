#include "music_stand/AnnotationsManagerRenderer.hpp"

#include <QtCanvasPainter/QCanvasPainter>

#include "music_stand/qml/AnnotationsManager.hpp"

namespace music_stand {
// override
void AnnotationsManagerRenderer::synchronizeData (QCanvasPainterItem* item) {
    auto& view = dynamic_cast<qml::AnnotationsManager&>(*item);
    auto const& src = view.active_stroke();

    if (src) {
        stroke_.color = src->color;
        stroke_.path.addPath(
            src->path,
            stroke_.path.commandsSize(),
            src->path.commandsSize() - stroke_.path.commandsSize()
        );
    } else {
        stroke_.path.clear();
    }
}

// override
void AnnotationsManagerRenderer::paint (QCanvasPainter* painter) {
    if (not stroke_.path.isEmpty()) {
        painter->setStrokeStyle(stroke_.color);
        painter->stroke(stroke_.path);
    }
}
}  // namespace music_stand
