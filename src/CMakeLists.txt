qt_add_executable(
    music-stand
    main.cpp
    music_stand/AnnotationsRenderer.cpp
    music_stand/AnnotationsViewBase.cpp
    music_stand/Application.cpp
)

set_target_properties(
    music-stand
    PROPERTIES
        AUTORCC ON
)

target_sources(
    music-stand
    PRIVATE
        FILE_SET HEADERS
        FILES
            music_stand/Annotations.hpp
            music_stand/AnnotationsRenderer.hpp
            music_stand/AnnotationsViewBase.hpp
            music_stand/Application.hpp
            music_stand/Stroke.hpp
)

target_include_directories(
    music-stand
    PRIVATE
        # Needed for generated C++ files to find the includes.
        ${CMAKE_CURRENT_SOURCE_DIR}/music_stand/qml
)

qt_add_qml_module(
    music-stand
    URI music-stand

    QML_FILES
        music_stand/AnnotatedPdfPageView.qml
        music_stand/ColorSquare.qml
        music_stand/FooterToolBar.qml
        music_stand/HeaderToolBar.qml
        music_stand/Main.qml

    RESOURCES
        music_stand/music_stand.qrc

    SOURCES
        music_stand/qml/AnnotationsDocument.cpp
        music_stand/qml/AnnotationsDocument.hpp
        music_stand/qml/AnnotationsManager.cpp
        music_stand/qml/AnnotationsManager.hpp
        music_stand/qml/AnnotationsPageView.cpp
        music_stand/qml/AnnotationsPageView.hpp
        SOURCES music_stand/AnnotationsManagerRenderer.cpp
        SOURCES music_stand/AnnotationsManagerRenderer.hpp
)

target_link_libraries(
    music-stand
    PRIVATE
        Qt::CanvasPainter
        Qt::Core
        Qt::Gui
        Qt::Qml
)

install(
    TARGETS music-stand
    RUNTIME DESTINATION music-stand
    BUNDLE DESTINATION music-stand
    LIBRARY DESTINATION music-stand
)
