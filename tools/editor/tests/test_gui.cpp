#include <catch2/catch_test_macros.hpp>

#include <QApplication>
#include <QListWidget>
#include <QSpinBox>
#include <QMimeData>
#include <QPixmap>

#include "DataProject.hpp"
#include "JsonConvert.hpp"
#include "JsonTreeEditor.hpp"
#include "MapEditorWidget.hpp"
#include "Categories.hpp"
#include "EntityPage.hpp"
#include "FootprintWidget.hpp"
#include "FormEditors.hpp"
#include "MainWindow.hpp"
#include "PropertiesDialog.hpp"
#include "SettingsPage.hpp"
#include "TextsPage.hpp"

using namespace pokelib::editor;

namespace {

QApplication& app() {
    static int argc = 1;
    static char name[] = "tests";
    static char* argv[] = {name, nullptr};
    static QApplication application(argc, argv);
    return application;
}

}

TEST_CASE("the json tree shows a file and writes it back unchanged", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    for (const auto& file : {"config/world.json", "species/pikachu.json", "locales/en.json"}) {
        INFO(file);
        const auto value = project.read(file);
        JsonTreeEditor editor(value);
        CHECK_FALSE(editor.isModified());
        CHECK(toText(editor.toJson()) == toText(value));
    }
}

TEST_CASE("the map editor renders and returns the same map", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto value = project.read("maps/dawnbrook.json");
    MapEditorWidget editor(MapDocument::fromJson(value), project.catalog(), project.lookups());
    editor.resize(900, 600);
    CHECK_FALSE(editor.grab().isNull());
    CHECK_FALSE(editor.isModified());
    CHECK(toText(editor.toJson()) == toText(value));
}

TEST_CASE("dropping a building on the grid places it and marks the map modified", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto catalog = project.catalog();
    auto document = MapDocument::create("scratch", 30, 20, '.');
    MapCanvas canvas(document, catalog);
    bool changed = false;
    QObject::connect(&canvas, &MapCanvas::changed, [&] { changed = true; });

    QMimeData mime;
    mime.setData("application/x-pokelib-placement", QByteArray("0:player_house"));
    CHECK(canvas.dropMime(mime, QPoint(5, 3)));

    REQUIRE(document.placements().size() == 1);
    CHECK(document.placements()[0].x() == 5);
    CHECK(document.placements()[0].y() == 3);
    CHECK(changed);
    CHECK(canvas.selected() == 0);

    CHECK_FALSE(canvas.dropMime(mime, QPoint(6, 4)));
    CHECK(document.placements().size() == 1);
    CHECK_FALSE(canvas.dropMime(mime, QPoint(29, 19)));

    QMimeData other;
    CHECK_FALSE(canvas.dropMime(other, QPoint(20, 10)));
}

TEST_CASE("every entity file goes through its form and comes back identical", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto lookups = project.lookups();
    std::size_t checked = 0;
    for (const auto& category : categories()) {
        if (category.kind != PageKind::Entities || category.directory == "maps") continue;
        for (const auto& id : project.idsIn(category.directory)) {
            const auto value = project.read(category.directory + "/" + id + ".json");
            auto editor = makeEditor(*category.schema, &value, lookups, [] {});
            INFO(category.id << " " << id);
            CHECK(toText(editor->read()) == toText(value));
            ++checked;
        }
    }
    CHECK(checked > 100);
}

TEST_CASE("every settings file goes through its form and comes back identical", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto lookups = project.lookups();
    for (const auto& category : categories()) {
        if (category.kind != PageKind::Settings) continue;
        const auto value = project.read(category.file);
        auto editor = makeEditor(*category.schema, &value, lookups, [] {});
        INFO(category.id);
        CHECK(toText(editor->read()) == toText(value));
    }
}

TEST_CASE("a form notices edits and writes them", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto lookups = project.lookups();
    const auto value = project.read("moves/thunderbolt.json");
    int edits = 0;
    auto editor = makeEditor(*findCategory("moves")->schema, &value, lookups, [&] { ++edits; });
    auto spin = editor->widget().findChildren<QSpinBox*>();
    REQUIRE_FALSE(spin.isEmpty());
    spin.front()->setValue(spin.front()->value() + 1);
    CHECK(edits > 0);
    CHECK(toText(editor->read()) != toText(value));
}

TEST_CASE("the editor window opens a project and shows every category", "[editor][gui]") {
    app();
    const auto dir = std::filesystem::temp_directory_path() / "pokelib_editor_window_test";
    std::filesystem::remove_all(dir);
    std::filesystem::copy(POKELIB_DATA_DIR, dir, std::filesystem::copy_options::recursive);
    {
        MainWindow window;
        window.resize(1300, 800);
        REQUIRE(window.openProject(QString::fromStdString(dir.string())));
        CHECK_FALSE(window.grab().isNull());
    }
    std::filesystem::remove_all(dir);
}

TEST_CASE("an entity page lists the entities and opens one", "[editor][gui]") {
    app();
    EditorContext context(POKELIB_DATA_DIR);
    for (const char* id : {"species", "moves", "items", "abilities", "trainers", "shops", "quests", "buildings", "maps"}) {
        EntityPage page(context, *findCategory(id));
        page.resize(1200, 800);
        CHECK_FALSE(page.grab().isNull());
        CHECK_FALSE(page.isModified());
    }
    for (const char* id : {"world", "game", "battle", "natures", "growth"}) {
        SettingsPage page(context, *findCategory(id));
        page.resize(1000, 700);
        CHECK_FALSE(page.grab().isNull());
        CHECK_FALSE(page.isModified());
    }
    TypesPage types(context, *findCategory("types"));
    CHECK_FALSE(types.grab().isNull());
    TextsPage texts(context);
    CHECK_FALSE(texts.grab().isNull());
}

TEST_CASE("every placement of the shipped maps fits the placement forms", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto lookups = project.lookups();
    std::size_t checked = 0;
    for (const auto& id : project.idsIn("maps")) {
        const auto map = MapDocument::fromJson(project.read("maps/" + id + ".json"));
        for (const auto& placement : map.placements()) {
            pokelib::core::JsonValue value = pokelib::core::JsonValue::object();
            for (const auto& [key, field] : placement.fields) value.set(key, field);
            const auto schema = placementSchema(placement.kind);
            const auto problems = conformance(*schema, value, lookups, id);
            INFO(id);
            for (const auto& problem : problems) INFO(problem);
            CHECK(problems.empty());
            auto editor = makeEditor(*schema, &value, lookups, [] {});
            CHECK(toText(editor->read()) == toText(value));
            ++checked;
        }
    }
    CHECK(checked > 10);
}

TEST_CASE("the footprint paints a facade and returns it", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto catalog = project.catalog();
    FootprintWidget plain(4, 3, 1, 2, {}, catalog.tiles);
    CHECK(plain.facade().empty());
    plain.findChild<FootprintCanvas*>()->setTool(FootprintCanvas::Tool::Facade);
    plain.findChild<FootprintCanvas*>()->setBrush('W');
    plain.findChild<FootprintCanvas*>()->setSize(5, 3);
    CHECK(plain.facade().empty());

    FootprintWidget painted(3, 2, 0, 1, {"WWW", "W_W"}, catalog.tiles);
    REQUIRE(painted.facade().size() == 2);
    painted.findChild<FootprintCanvas*>()->setSize(4, 3);
    REQUIRE(painted.facade().size() == 3);
    CHECK(painted.facade()[0].size() == 4);
    CHECK(painted.facade()[1][1] == '_');
    painted.findChild<FootprintCanvas*>()->clearFacade();
    CHECK(painted.facade().empty());
    CHECK_FALSE(painted.grab().isNull());
}

TEST_CASE("the shipped buildings keep their facade through the page", "[editor][gui]") {
    app();
    DataProject project(POKELIB_DATA_DIR);
    const auto center = project.read("buildings/marlow_center.json");
    REQUIRE(member(center, "facade") != nullptr);
    CHECK(member(center, "facade")->asArray().size() == 7);
    CHECK(project.catalog().building("marlow_center")->facade.size() == 7);
}

TEST_CASE("an entity page undoes and redoes a change", "[editor][gui]") {
    app();
    EditorContext context(POKELIB_DATA_DIR);
    EntityPage page(context, *findCategory("buildings"));
    page.resize(1200, 800);
    auto* list = page.findChild<QListWidget*>();
    REQUIRE(list != nullptr);
    list->setCurrentRow(0);
    CHECK_FALSE(page.canUndo());
    CHECK_FALSE(page.isModified());
    const int before = page.findChild<FootprintCanvas*>()->footprintWidth();
    page.findChild<FootprintCanvas*>()->setSize(before + 1, 6);
    CHECK(page.isModified());
    CHECK(page.canUndo());
    CHECK_FALSE(page.canRedo());
    page.undo();
    app().processEvents();
    CHECK(page.canRedo());
    CHECK_FALSE(page.canUndo());
    bool restored = false;
    for (auto* canvas : page.findChildren<FootprintCanvas*>())
        if (canvas->isVisibleTo(&page) || canvas->footprintWidth() == before) restored = restored || canvas->footprintWidth() == before;
    CHECK(restored);
    page.redo();
    CHECK(page.canUndo());
}
