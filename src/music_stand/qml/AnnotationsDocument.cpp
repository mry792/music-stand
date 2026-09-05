#include "AnnotationsDocument.hpp"

namespace music_stand::qml {
AnnotationsDocument::AnnotationsDocument (QObject* parent)
      : QObject{parent} {}

Annotations& AnnotationsDocument::annotationsPage(qsizetype value) {
    if (pageCount() <= value) {
        setPageCount(value + 1);
    }

    return annotations_by_page_.at(value);
}

void AnnotationsDocument::setPageCount (qsizetype value) {
    if (value != annotations_by_page_.size()) {
        annotations_by_page_.resize(value);
        pageCountChanged();
    }
}
}  // namespace music_stand::qml
