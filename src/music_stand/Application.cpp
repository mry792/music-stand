#include "music_stand/Application.hpp"

#include <QtCore/QString>
#include <QtCore/QUrl>

namespace music_stand {
Application::Application (int argc, char* argv[])
      : QGuiApplication(argc, argv) {
    using Qt::Literals::StringLiterals::operator ""_s;

    setApplicationName("Music Stand");
    setOrganizationName("M. Emery Goss");
    setApplicationVersion("0.0.1");

    engine_.setInitialProperties({
        {"source", u"qrc:/test-data/resources/test.pdf"_s},
    });
    engine_.loadFromModule("music-stand", "Main");
}
}  // namespace music_stand
