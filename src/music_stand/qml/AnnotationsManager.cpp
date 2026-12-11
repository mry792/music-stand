#include "music_stand/qml/AnnotationsManager.hpp"

#include "music_stand/AnnotationsManagerRenderer.hpp"
#include "music_stand/qml/AnnotationsDocument.hpp"

namespace music_stand::qml {
/**
 * @name public
 * @{
 */

// override
std::optional<Stroke> const& AnnotationsManager::active_stroke () const {
    return active_stroke_;
}

/**
 * @}
 */

/**
 * @name public slots
 * @{
 */

void AnnotationsManager::startStroke (QColor target_color) {
    active_stroke_.emplace(Stroke{target_color});
}

void AnnotationsManager::finishStroke () {
    assert(document_);
    document_->addStroke(current_page_, std::move(active_stroke_).value());
    active_stroke_.reset();

    // Redraw the now-empty canvas.
    update();
}

void AnnotationsManager::addVertex (QPointF vertex) {
    auto& path = active_stroke_.value().path;
    if (path.isEmpty()) {
        path.moveTo(vertex);
    } else {
        path.lineTo(vertex);
        update();
    }
}

/**
 * @}
 */

/**
 * @name private
 * @{
 */

// override
QCanvasPainterItemRenderer* AnnotationsManager::createItemRenderer () const {
    return new AnnotationsManagerRenderer{};
}

/**
 * @}
 */
}  // namespace music_stand::qml
