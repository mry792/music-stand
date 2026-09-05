#include "AnnotationsPageView.hpp"

#include <algorithm>
#include <cassert>
#include <stdexcept>

#include "music_stand/qml/AnnotationsDocument.hpp"
#include "music_stand/qml/AnnotationsRenderer.hpp"

namespace music_stand::qml {
// public
// {

AnnotationsPageView::AnnotationsPageView (QQuickItem* parent)
      : QCanvasPainterItem{parent} {
    QColor clear{0, 0, 0, 0};
    setAlphaBlending(true);
    setFillColor(clear);

    connect(
        this, &AnnotationsPageView::documentChanged,
        this, &QQuickItem::update
    );
    connect(
        this, &AnnotationsPageView::currentPageChanged,
        this, &QQuickItem::update
    );
}

AnnotationsDocument* AnnotationsPageView::document () const {
    return document_;
}

qsizetype AnnotationsPageView::currentPage () const {
    return current_page_;
}

Annotations& AnnotationsPageView::annotations() {
    assert(document_);
    return document_->annotationsPage(current_page_);
}

Annotations const& AnnotationsPageView::annotations () const {
    assert(document_);
    return document_->annotationsPage(current_page_);
}

// }

// public slots
// {

void AnnotationsPageView::setDocument (AnnotationsDocument* document) {
    if (document_ != document) {
        document_ = document;
        setCurrentPage_noNotify(0u);

        documentChanged();
        currentPageChanged();
    }
}

void AnnotationsPageView::setCurrentPage (qsizetype value) {
    if (setCurrentPage_noNotify(value)) {
        currentPageChanged();
    }
}

void AnnotationsPageView::startStroke (QColor target_color) {
    auto& strokes = annotations().strokes;
    strokes.push_back(Stroke{target_color, {}});
}

void AnnotationsPageView::finishStroke () {
    // No-op.
}

void AnnotationsPageView::addVertex (QPointF vertex) {
    auto& strokes = annotations().strokes;

    if (strokes.empty()) {
        throw std::runtime_error{
            "Attempt to add vertex when there is no active stroke.",
        };
    }

    auto& active_path = strokes.back().path;
    if (active_path.isEmpty()) {
        active_path.moveTo(vertex);
    } else {
        active_path.lineTo(vertex);
        update();
    }

    first_dirty_idx_ = std::min(first_dirty_idx_, strokes.size() - 1);
}

// }

// private
// {

// override
QCanvasPainterItemRenderer* AnnotationsPageView::createItemRenderer () const {
    return new AnnotationsRenderer{};
}

bool AnnotationsPageView::setCurrentPage_noNotify (qsizetype value) {
    if (current_page_ != value) {
        current_page_ = value;
        first_dirty_idx_ = 0u;
        return true;
    }

    return false;
}

// }
}  // namespace music_stand::qml
