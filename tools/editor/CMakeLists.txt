add_library(pokelib_editor_logic STATIC
    src/JsonConvert.cpp
    src/MapDocument.cpp
    src/DataProject.cpp
    src/Schema.cpp
    src/Categories.cpp
    src/LocaleStore.cpp
)
target_include_directories(pokelib_editor_logic PUBLIC src)
target_link_libraries(pokelib_editor_logic PUBLIC pokelib::pokelib pokelib::core)
target_include_directories(pokelib_editor_logic PUBLIC ${PROJECT_SOURCE_DIR}/core/include)
target_compile_options(pokelib_editor_logic PRIVATE ${POKELIB_WARNINGS})

if(POKELIB_BUILD_TESTS)
    find_package(Catch2 REQUIRED)
    include(Catch)
    add_executable(pokelib_editor_tests
        tests/test_json_convert.cpp
        tests/test_data_project.cpp
        tests/test_map_document.cpp
        tests/test_schema.cpp
    )
    target_compile_definitions(pokelib_editor_tests PRIVATE POKELIB_DATA_DIR="${PROJECT_SOURCE_DIR}/tests/data")
    target_link_libraries(pokelib_editor_tests PRIVATE pokelib_editor_logic Catch2::Catch2WithMain)
    catch_discover_tests(pokelib_editor_tests)
endif()

find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
    set(POKELIB_EDITOR_QT Qt6::Widgets)
else()
    find_package(Qt5 QUIET COMPONENTS Widgets)
    if(Qt5_FOUND)
        set(POKELIB_EDITOR_QT Qt5::Widgets)
    endif()
endif()

if(POKELIB_EDITOR_QT)
    set(CMAKE_AUTOMOC ON)
    add_library(pokelib_editor_widgets STATIC
        src/DocumentWidget.cpp
        src/JsonTreeEditor.cpp
        src/FormEditors.cpp
        src/EditorContext.cpp
        src/FootprintWidget.cpp
        src/EntityPage.cpp
        src/SettingsPage.cpp
        src/TextsPage.cpp
        src/MapEditorWidget.cpp
        src/PropertiesDialog.cpp
        src/MainWindow.cpp
    )
    target_include_directories(pokelib_editor_widgets PUBLIC src)
    target_link_libraries(pokelib_editor_widgets PUBLIC pokelib_editor_logic ${POKELIB_EDITOR_QT})
    target_compile_options(pokelib_editor_widgets PRIVATE ${POKELIB_WARNINGS})

    add_executable(pokelib_editor src/main.cpp)
    target_link_libraries(pokelib_editor PRIVATE pokelib_editor_widgets)
    target_compile_options(pokelib_editor PRIVATE ${POKELIB_WARNINGS})

    if(POKELIB_BUILD_TESTS)
        add_executable(pokelib_editor_gui_tests tests/test_gui.cpp)
        target_compile_definitions(pokelib_editor_gui_tests PRIVATE POKELIB_DATA_DIR="${PROJECT_SOURCE_DIR}/tests/data")
        target_link_libraries(pokelib_editor_gui_tests PRIVATE pokelib_editor_widgets Catch2::Catch2WithMain)
        catch_discover_tests(pokelib_editor_gui_tests PROPERTIES ENVIRONMENT QT_QPA_PLATFORM=offscreen)
    endif()
else()
    message(STATUS "Qt Widgets not found: the data editor (pokelib_editor) is not built")
endif()
