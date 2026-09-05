#pragma once

#include <vector>

#include <QtCore/QObject>
#include <QtCore/QtTypes>
#include <QtQmlIntegration/QtQmlIntegration>

#include "music_stand/Annotations.hpp"

namespace music_stand::qml {
class AnnotationsDocument : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(
        qsizetype pageCount
        READ pageCount
        WRITE setPageCount
        NOTIFY pageCountChanged
    )

  public:
    explicit AnnotationsDocument (QObject* parent = nullptr);

    qsizetype pageCount () const { return annotations_by_page_.size(); }

    Annotations& annotationsPage(qsizetype value);

  public slots:
    void setPageCount (qsizetype value);

  signals:
    void pageCountChanged ();

  private:
    std::vector<Annotations> annotations_by_page_;
};
}  // namespace music_stand::qml
