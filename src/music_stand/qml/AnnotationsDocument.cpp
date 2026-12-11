#include "AnnotationsDocument.hpp"

namespace music_stand::qml {
AnnotationsDocument::AnnotationsDocument (QObject* parent)
      : QObject{parent} {}

Annotations& AnnotationsDocument::annotationsPage (qsizetype page_idx) {
    if (pageCount() <= page_idx) {
        setPageCount(page_idx + 1);
    }

    return annotations_by_page_.at(page_idx);
}

void AnnotationsDocument::addStroke (qsizetype page_idx, Stroke&& stroke) {
    annotationsPage(page_idx).strokes.emplace_back(std::move(stroke));
    emit annotationsChanged(page_idx);
}

/**
 * @name public slots
 * @{
 */

void AnnotationsDocument::setPageCount (qsizetype value) {
    if (value != annotations_by_page_.size()) {
        annotations_by_page_.resize(value);
        pageCountChanged();
    }
}

/**
 * @}
 */
}  // namespace music_stand::qml
