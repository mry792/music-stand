#include "AnnotationsPageView.hpp"

#include <cassert>

#include "music_stand/qml/AnnotationsDocument.hpp"
#include "music_stand/AnnotationsRenderer.hpp"

namespace music_stand::qml {
/**
 * @name public
 * @{
 */

AnnotationsPageView::AnnotationsPageView (QQuickItem* parent)
      : AnnotationsViewBase{parent} {
    // QML can set these properties without going through the
    // property's writer function. However, they will still
    // emit the changed signal.
    connect(
        this, &AnnotationsPageView::documentChanged,
        this, &AnnotationsPageView::on_document_changed_
    );
    connect(
        this, &AnnotationsPageView::currentPageChanged,
        this, &QCanvasPainterItem::update
    );
}

Annotations const* AnnotationsPageView::annotations () const {
    if (not document_) {
        return nullptr;
    }

    return &(document_->annotationsPage(current_page_));
}

/**
 * @}
 */

/**
 * @name private
 * @{
 */

// override
QCanvasPainterItemRenderer* AnnotationsPageView::createItemRenderer () const {
    return new AnnotationsRenderer{};
}


void AnnotationsPageView::on_document_changed_ () {
    if (update_conn_) {
        disconnect(*update_conn_);
    }

    if (document_) {
        update_conn_.emplace(connect(
            document_, &AnnotationsDocument::annotationsChanged,
            this, &AnnotationsPageView::on_annotations_changed_
        ));
    }

    update();
}

void AnnotationsPageView::on_annotations_changed_ (qsizetype page_idx) {
    if (current_page_ == page_idx) {
        update();
    }
}

/**
 * @}
 */
}  // namespace music_stand::qml
