#include "EntityPage.hpp"

#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QSplitter>
#include <QVBoxLayout>

#include <algorithm>

#include "JsonConvert.hpp"
#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

using core::JsonValue;

QString q(const std::string& text) { return QString::fromStdString(text); }

std::vector<std::string> splitPath(const std::string& path) {
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (true) {
        const std::size_t slash = path.find('/', start);
        if (slash == std::string::npos) {
            parts.push_back(path.substr(start));
            return parts;
        }
        parts.push_back(path.substr(start, slash - start));
        start = slash + 1;
    }
}

std::string stringOf(const JsonValue& object, std::string_view key) {
    const JsonValue* value = member(object, key);
    return value && value->isString() ? value->asString() : std::string();
}

int intOf(const JsonValue& object, std::string_view key, int fallback) {
    const JsonValue* value = member(object, key);
    return value && value->isInteger() ? static_cast<int>(value->asInteger()) : fallback;
}

QWidget& scrolled(QWidget& content) {
    auto& area = adopt<QScrollArea>();
    area.setWidgetResizable(true);
    area.setWidget(&content);
    area.setFrameShape(QFrame::NoFrame);
    return area;
}

}

EntityPage::EntityPage(EditorContext& context, const Category& category, QWidget* parent)
    : Page(parent), ctx_(context), category_(category), search_(adopt<QLineEdit>()), list_(adopt<QListWidget>()),
      title_(adopt<QLabel>()), tabs_(adopt<QTabWidget>()) {
    auto& root = adopt<QHBoxLayout>(this);
    auto& split = adopt<QSplitter>();
    root.addWidget(&split);

    auto& left = adopt<QWidget>();
    auto& leftLayout = adopt<QVBoxLayout>(&left);
    leftLayout.setContentsMargins(0, 0, 0, 0);
    search_.setPlaceholderText("Search...");
    leftLayout.addWidget(&search_);
    leftLayout.addWidget(&list_, 1);
    const QString noun = q(category.noun);
    auto& add = adopt<QPushButton>("New " + noun);
    auto& duplicate = adopt<QPushButton>("Duplicate");
    auto& remove = adopt<QPushButton>("Delete");
    leftLayout.addWidget(&add);
    auto& row = adopt<QHBoxLayout>();
    row.addWidget(&duplicate);
    row.addWidget(&remove);
    leftLayout.addLayout(&row);
    left.setMinimumWidth(200);
    left.setMaximumWidth(300);

    auto& right = adopt<QWidget>();
    auto& rightLayout = adopt<QVBoxLayout>(&right);
    auto& header = adopt<QHBoxLayout>();
    QFont font = title_.font();
    font.setBold(true);
    font.setPointSize(font.pointSize() + 3);
    title_.setFont(font);
    auto& saveButton = adopt<QPushButton>("Save");
    auto& revertButton = adopt<QPushButton>("Revert");
    header.addWidget(&title_, 1);
    header.addWidget(&revertButton);
    header.addWidget(&saveButton);
    rightLayout.addLayout(&header);
    rightLayout.addWidget(&tabs_, 1);

    split.addWidget(&left);
    split.addWidget(&right);
    split.setStretchFactor(1, 1);

    connect(&add, &QPushButton::clicked, this, &EntityPage::newEntity);
    connect(&duplicate, &QPushButton::clicked, this, &EntityPage::duplicateEntity);
    connect(&remove, &QPushButton::clicked, this, &EntityPage::deleteEntity);
    connect(&saveButton, &QPushButton::clicked, this, [this] { save(); });
    connect(&revertButton, &QPushButton::clicked, this, [this] {
        if (currentId_.empty()) return;
        const std::string id = currentId_;
        modified_ = false;
        openEntity(id);
        emit modifiedChanged();
    });
    connect(&list_, &QListWidget::currentItemChanged, this, [this] { listSelectionChanged(); });
    connect(&search_, &QLineEdit::textChanged, this, &EntityPage::filterList);
    refreshList({});
}

void EntityPage::refreshList(const std::string& select) {
    const QSignalBlocker blocker(list_);
    list_.clear();
    for (const auto& id : ctx_.project.idsIn(category_.directory)) list_.addItem(q(id));
    filterList(search_.text());
    if (!select.empty())
        for (int i = 0; i < list_.count(); ++i)
            if (list_.item(i)->text().toStdString() == select) list_.setCurrentRow(i);
}

void EntityPage::filterList(const QString& text) {
    for (int i = 0; i < list_.count(); ++i) list_.item(i)->setHidden(!list_.item(i)->text().contains(text, Qt::CaseInsensitive));
}

void EntityPage::reload() {
    ctx_.locales.reload();
    ctx_.refresh();
    const std::string keep = currentId_;
    modified_ = false;
    clearDetails();
    refreshList(keep);
    if (!keep.empty() && list_.currentRow() >= 0) openEntity(keep);
    emit modifiedChanged();
}

bool EntityPage::confirmLeave() {
    if (!modified_) return true;
    const auto answer = QMessageBox::question(this, "Unsaved changes", q("Save " + currentId_ + " before leaving it?"),
                                              QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
    if (answer == QMessageBox::Cancel) return false;
    if (answer == QMessageBox::Save) return save();
    modified_ = false;
    emit modifiedChanged();
    return true;
}

void EntityPage::listSelectionChanged() {
    QListWidgetItem* item = list_.currentItem();
    if (!item) return;
    const std::string id = item->text().toStdString();
    if (id == currentId_) return;
    if (!confirmLeave()) {
        const QSignalBlocker blocker(list_);
        for (int i = 0; i < list_.count(); ++i)
            if (list_.item(i)->text().toStdString() == currentId_) list_.setCurrentRow(i);
        return;
    }
    openEntity(id);
}

void EntityPage::clearDetails() {
    form_.reset();
    nameEdits_.clear();
    mapEditor_.reset();
    footprint_.reset();
    interior_.reset();
    interiorMap_.clear();
    while (tabs_.count() > 0) {
        QWidget* widget = tabs_.widget(0);
        tabs_.removeTab(0);
        widget->deleteLater();
    }
    currentId_.clear();
    title_.clear();
}

void EntityPage::markModified() {
    if (loading_) return;
    recordHistory();
    if (!modified_) {
        modified_ = true;
        emit modifiedChanged();
    }
}

std::string EntityPage::nameKeyOf(const JsonValue& json) const { return stringOf(json, "nameKey"); }

std::optional<std::string> EntityPage::interiorId(const JsonValue& json) const {
    const JsonValue* interior = member(json, "interior");
    if (!interior) return std::nullopt;
    const std::string id = stringOf(*interior, "map");
    return id.empty() ? std::nullopt : std::optional<std::string>(id);
}

void EntityPage::openEntity(const std::string& id) {
    JsonValue json;
    try {
        json = ctx_.project.read(category_.directory + "/" + id + ".json");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Open", e.what());
        return;
    }
    showEntity(id, std::move(json));
    history_.clear();
    historyPos_ = 0;
    if (form_ || mapEditor_) {
        JsonValue first = collect();
        std::string text = toText(first);
        history_.push_back(Snapshot{std::move(first), std::move(text)});
    }
}

void EntityPage::recordHistory() {
    if (restoring_ || history_.empty() || (!form_ && !mapEditor_)) return;
    JsonValue now = collect();
    std::string text = toText(now);
    if (text == history_[historyPos_].text) return;
    history_.resize(historyPos_ + 1);
    history_.push_back(Snapshot{std::move(now), std::move(text)});
    if (history_.size() > 200) history_.erase(history_.begin());
    historyPos_ = history_.size() - 1;
}

void EntityPage::stepHistory(int direction) {
    if (currentId_.empty()) return;
    const std::size_t target = static_cast<std::size_t>(static_cast<long>(historyPos_) + direction);
    if (target >= history_.size()) return;
    std::vector<QString> texts;
    for (const NameEdit& edit : nameEdits_) texts.push_back(edit.edit.get().text());
    historyPos_ = target;
    restoring_ = true;
    showEntity(currentId_, history_[historyPos_].json);
    if (texts.size() == nameEdits_.size())
        for (std::size_t i = 0; i < texts.size(); ++i) nameEdits_[i].edit.get().setText(texts[i]);
    restoring_ = false;
    if (!modified_) {
        modified_ = true;
        emit modifiedChanged();
    }
}

void EntityPage::showEntity(std::string id, JsonValue json) {
    loading_ = true;
    clearDetails();
    currentId_ = id;
    title_.setText(q(category_.noun + ": " + id));
    auto changed = [this] { markModified(); };

    auto& details = adopt<QWidget>();
    auto& layout = adopt<QVBoxLayout>(&details);
    if (category_.kind != PageKind::Maps || !category_.schema->fields.empty()) {
        const bool onlyHidden = std::ranges::all_of(category_.schema->fields, [](const Field& f) { return f.hidden || f.readOnly; });
        form_ = makeEditor(*category_.schema, &json, ctx_.lookups, changed);
        if (!onlyHidden || category_.kind != PageKind::Maps) layout.addWidget(&form_->widget());
    }

    if (!category_.bindings.empty()) {
        auto& box = adopt<QGroupBox>("Names and texts");
        auto& form = adopt<QFormLayout>(&box);
        const std::string nameKey = nameKeyOf(json);
        for (std::size_t b = 0; b < category_.bindings.size(); ++b) {
            const auto& binding = category_.bindings[b];
            const std::string path = expandPath(binding.path, id, nameKey);
            for (const auto& language : ctx_.locales.languages()) {
                auto& edit = adopt<QLineEdit>(q(ctx_.locales.text(language, path).value_or("")));
                connect(&edit, &QLineEdit::textEdited, this, [this] { markModified(); });
                form.addRow(q(binding.label + " (" + ctx_.locales.languageName(language) + ")"), &edit);
                nameEdits_.push_back(NameEdit{b, language, edit});
            }
        }
        layout.addWidget(&box);
    }
    layout.addStretch(1);
    tabs_.addTab(&scrolled(details), "Details");

    if (category_.kind == PageKind::Maps) {
        auto& editor = adopt<MapEditorWidget>(MapDocument::fromJson(json), ctx_.catalog(), ctx_.lookups);
        connect(&editor, &DocumentWidget::modifiedChanged, this, [this] { markModified(); });
        tabs_.insertTab(0, &editor, "Grid");
        tabs_.setCurrentIndex(0);
        mapEditor_ = editor;
    }

    if (category_.hasInterior) {
        std::vector<std::string> facade;
        if (const JsonValue* rows = member(json, "facade"))
            for (const JsonValue& row : rows->asArray()) facade.push_back(row.asString());
        auto& footprint = adopt<FootprintWidget>(intOf(json, "width", 8), intOf(json, "height", 6),
                                                 member(json, "door") ? intOf(*member(json, "door"), "x", 0) : 0,
                                                 member(json, "door") ? intOf(*member(json, "door"), "y", 0) : 0,
                                                 std::move(facade), ctx_.catalog().tiles);
        connect(&footprint, &FootprintWidget::changed, this, [this] { markModified(); });
        tabs_.insertTab(1, &footprint, "Footprint and door");
        footprint_ = footprint;
        addInteriorTab(json);
    }
    loading_ = false;
}

void EntityPage::addInteriorTab(const JsonValue& json) {
    const auto mapId = interiorId(json);
    if (!mapId || !std::filesystem::exists(ctx_.project.root() / "maps" / (*mapId + ".json"))) {
        auto& holder = adopt<QWidget>();
        auto& layout = adopt<QVBoxLayout>(&holder);
        layout.addWidget(&adopt<QLabel>("This building has no interior map yet."));
        auto& create = adopt<QPushButton>("Create interior map");
        create.setMaximumWidth(220);
        layout.addWidget(&create);
        layout.addStretch(1);
        tabs_.addTab(&holder, "Interior");
        connect(&create, &QPushButton::clicked, this, [this] {
            if (!save()) return;
            const std::string interiorName = currentId_ + "_inside";
            const auto catalog = ctx_.catalog();
            auto map = MapDocument::create(interiorName, 16, 12, catalog.firstWalkableSymbol());
            map.setNameKey("building.name." + currentId_);
            ctx_.project.write("maps/" + interiorName + ".json", map.toJson());
            JsonValue json = ctx_.project.read("buildings/" + currentId_ + ".json");
            JsonValue interior = JsonValue::object();
            interior.set("map", JsonValue::string(interiorName));
            interior.set("x", JsonValue::integer(8));
            interior.set("y", JsonValue::integer(10));
            ctx_.project.write("buildings/" + currentId_ + ".json", withMember(json, "interior", std::move(interior)));
            ctx_.refresh();
            const std::string id = currentId_;
            openEntity(id);
            tabs_.setCurrentIndex(tabs_.count() - 1);
            emit message(q("Created maps/" + interiorName + ".json"));
        });
        return;
    }
    interiorMap_ = *mapId;
    auto& editor = adopt<MapEditorWidget>(MapDocument::fromJson(ctx_.project.read("maps/" + *mapId + ".json")), ctx_.catalog(), ctx_.lookups);
    connect(&editor, &DocumentWidget::modifiedChanged, this, [this] { markModified(); });
    tabs_.addTab(&editor, "Interior (" + q(*mapId) + ")");
    interior_ = editor;
}

JsonValue EntityPage::collect() const {
    if (mapEditor_) return mapEditor_->get().toJson();
    JsonValue json = form_->read();
    if (footprint_) {
        const FootprintWidget& f = footprint_->get();
        json = withMember(json, "width", JsonValue::integer(f.footprintWidth()));
        json = withMember(json, "height", JsonValue::integer(f.footprintHeight()));
        JsonValue door = JsonValue::object();
        door.set("x", JsonValue::integer(f.doorX()));
        door.set("y", JsonValue::integer(f.doorY()));
        json = withMember(json, "door", std::move(door));
        if (f.facade().empty()) {
            json = updated(json, {"facade"}, std::nullopt);
        } else {
            JsonValue rows = JsonValue::array();
            for (const std::string& row : f.facade()) rows.push(JsonValue::string(row));
            json = withMember(json, "facade", std::move(rows));
        }
    }
    return json;
}

void EntityPage::writeTexts(const std::string& id, const JsonValue& json) {
    const std::string nameKey = nameKeyOf(json);
    for (const auto& entry : nameEdits_) {
        const auto& binding = category_.bindings[entry.binding];
        const std::string path = expandPath(binding.path, id, nameKey);
        const std::string text = entry.edit.get().text().toStdString();
        if (!text.empty() || ctx_.locales.text(entry.language, path)) ctx_.locales.setText(entry.language, path, text);
    }
}

bool EntityPage::save() {
    if (currentId_.empty()) return true;
    try {
        JsonValue json = collect();
        for (const auto& binding : category_.bindings) {
            if (binding.jsonField.empty()) continue;
            const std::string path = expandPath(binding.path, currentId_, nameKeyOf(json));
            const bool any = std::ranges::any_of(nameEdits_, [&](const NameEdit& e) {
                return category_.bindings[e.binding].path == binding.path && !e.edit.get().text().isEmpty();
            });
            json = updated(json, splitPath(binding.jsonField), any ? std::optional<JsonValue>(JsonValue::string(path)) : std::nullopt);
        }
        writeTexts(currentId_, json);
        ctx_.project.write(category_.directory + "/" + currentId_ + ".json", json);
        if (interior_ && !interiorMap_.empty()) {
            ctx_.project.write("maps/" + interiorMap_ + ".json", interior_->get().toJson());
            interior_->get().markSaved();
        }
        if (mapEditor_) mapEditor_->get().markSaved();
        if (ctx_.locales.modified()) ctx_.locales.save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Save", e.what());
        return false;
    }
    modified_ = false;
    ctx_.refresh();
    emit message("Saved " + q(category_.directory + "/" + currentId_ + ".json"));
    emit modifiedChanged();
    return true;
}

std::string EntityPage::askId(const QString& title) {
    while (true) {
        bool ok = false;
        const QString id = QInputDialog::getText(this, title, "Id (lowercase letters, digits and underscores):", QLineEdit::Normal, {}, &ok).trimmed();
        if (!ok) return {};
        if (!QRegularExpression("^[a-z][a-z0-9_]*$").match(id).hasMatch()) {
            QMessageBox::warning(this, title, "The id must start with a letter and use only a-z, 0-9 and _.");
            continue;
        }
        if (std::filesystem::exists(ctx_.project.root() / category_.directory / (id.toStdString() + ".json"))) {
            QMessageBox::warning(this, title, "This id already exists.");
            continue;
        }
        return id.toStdString();
    }
}

void EntityPage::newEntity() {
    if (!confirmLeave()) return;
    const std::string id = askId("New " + q(category_.noun));
    if (id.empty()) return;
    try {
        JsonValue json;
        if (category_.kind == PageKind::Maps) {
            bool ok = false;
            const int w = QInputDialog::getInt(this, "New map", "Width:", 20, 1, 512, 1, &ok);
            if (!ok) return;
            const int h = QInputDialog::getInt(this, "New map", "Height:", 15, 1, 512, 1, &ok);
            if (!ok) return;
            auto map = MapDocument::create(id, w, h, ctx_.catalog().firstWalkableSymbol());
            map.setNameKey(expandPath(category_.nameKeyTemplate, id, {}));
            json = map.toJson();
        } else {
            json = defaultValue(*category_.schema, ctx_.lookups);
            json = withMember(json, "id", JsonValue::string(id));
            if (!category_.nameKeyTemplate.empty()) json = withMember(json, "nameKey", JsonValue::string(expandPath(category_.nameKeyTemplate, id, {})));
            if (category_.hasInterior) {
                json = withMember(json, "width", JsonValue::integer(10));
                json = withMember(json, "height", JsonValue::integer(8));
                JsonValue door = JsonValue::object();
                door.set("x", JsonValue::integer(5));
                door.set("y", JsonValue::integer(7));
                json = withMember(json, "door", std::move(door));
            }
        }
        const std::string nameKey = nameKeyOf(json);
        for (const auto& binding : category_.bindings) {
            if (!binding.jsonField.empty()) continue;
            const std::string path = expandPath(binding.path, id, nameKey);
            for (const auto& language : ctx_.locales.languages()) ctx_.locales.setText(language, path, id);
        }
        ctx_.project.write(category_.directory + "/" + id + ".json", json);
        if (ctx_.locales.modified()) ctx_.locales.save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "New", e.what());
        return;
    }
    ctx_.refresh();
    refreshList(id);
    openEntity(id);
    emit message(q("Created " + category_.directory + "/" + id + ".json: now fill in its details"));
}

void EntityPage::duplicateEntity() {
    if (currentId_.empty() || !confirmLeave()) return;
    const std::string source = currentId_;
    const std::string id = askId("Duplicate " + q(source));
    if (id.empty()) return;
    try {
        JsonValue json = ctx_.project.read(category_.directory + "/" + source + ".json");
        const std::string oldKey = nameKeyOf(json);
        json = withMember(json, "id", JsonValue::string(id));
        if (!category_.nameKeyTemplate.empty()) json = withMember(json, "nameKey", JsonValue::string(expandPath(category_.nameKeyTemplate, id, {})));
        const std::string newKey = nameKeyOf(json);
        for (const auto& binding : category_.bindings) {
            const std::string from = expandPath(binding.path, source, oldKey);
            const std::string to = expandPath(binding.path, id, newKey);
            for (const auto& language : ctx_.locales.languages())
                if (const auto text = ctx_.locales.text(language, from)) ctx_.locales.setText(language, to, *text);
            if (!binding.jsonField.empty() && ctx_.locales.text(ctx_.locales.languages().front(), to))
                json = updated(json, splitPath(binding.jsonField), JsonValue::string(to));
        }
        ctx_.project.write(category_.directory + "/" + id + ".json", json);
        if (ctx_.locales.modified()) ctx_.locales.save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Duplicate", e.what());
        return;
    }
    ctx_.refresh();
    refreshList(id);
    openEntity(id);
}

void EntityPage::deleteEntity() {
    if (currentId_.empty()) return;
    const std::string id = currentId_;
    std::string question = "Delete " + category_.noun + " '" + id + "' and its texts?";
    const auto users = ctx_.project.filesUsing(id, category_.directory + "/" + id + ".json");
    if (users.empty()) {
        question += " No other file mentions it.";
    } else {
        question += " These files mention it and may need to be fixed by hand:";
        for (std::size_t i = 0; i < users.size() && i < 12; ++i) question += "\n  " + users[i];
        if (users.size() > 12) question += "\n  ... and " + std::to_string(users.size() - 12) + " more";
    }
    const auto answer = QMessageBox::question(this, "Delete", q(question));
    if (answer != QMessageBox::Yes) return;
    try {
        const JsonValue json = ctx_.project.read(category_.directory + "/" + id + ".json");
        const std::string nameKey = nameKeyOf(json);
        for (const auto& binding : category_.bindings) ctx_.locales.erase(expandPath(binding.path, id, nameKey));
        std::filesystem::remove(ctx_.project.root() / category_.directory / (id + ".json"));
        if (ctx_.locales.modified()) ctx_.locales.save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Delete", e.what());
        return;
    }
    modified_ = false;
    clearDetails();
    ctx_.refresh();
    refreshList({});
    emit modifiedChanged();
    emit message(q("Deleted " + id));
}

}
