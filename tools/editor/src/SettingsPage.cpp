#include "SettingsPage.hpp"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

#include "JsonConvert.hpp"
#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

using core::JsonValue;

QString q(const std::string& text) { return QString::fromStdString(text); }

}

SettingsPage::SettingsPage(EditorContext& context, const Category& category, QWidget* parent)
    : Page(parent), ctx_(context), category_(category), host_(adopt<QWidget>()) {
    auto& root = adopt<QVBoxLayout>(this);
    auto& header = adopt<QHBoxLayout>();
    auto& title = adopt<QLabel>(q(category.title + "  (" + category.file + ")"));
    QFont font = title.font();
    font.setBold(true);
    font.setPointSize(font.pointSize() + 3);
    title.setFont(font);
    auto& revert = adopt<QPushButton>("Revert");
    auto& saveButton = adopt<QPushButton>("Save");
    header.addWidget(&title, 1);
    header.addWidget(&revert);
    header.addWidget(&saveButton);
    root.addLayout(&header);
    auto& area = adopt<QScrollArea>();
    area.setWidgetResizable(true);
    area.setWidget(&host_);
    area.setFrameShape(QFrame::NoFrame);
    root.addWidget(&area, 1);
    connect(&saveButton, &QPushButton::clicked, this, [this] { save(); });
    connect(&revert, &QPushButton::clicked, this, [this] { reload(); });
    build();
}

void SettingsPage::build() {
    loading_ = true;
    form_.reset();
    for (QObject* child : host_.children()) child->deleteLater();
    delete host_.layout();
    auto& layout = adopt<QVBoxLayout>(&host_);
    const JsonValue json = ctx_.project.read(category_.file);
    form_ = makeEditor(*category_.schema, &json, ctx_.lookups, [this] {
        if (loading_ || modified_) return;
        modified_ = true;
        emit modifiedChanged();
    });
    layout.addWidget(&form_->widget());
    layout.addStretch(1);
    loading_ = false;
}

void SettingsPage::reload() {
    modified_ = false;
    build();
    emit modifiedChanged();
}

bool SettingsPage::save() {
    if (!form_) return true;
    try {
        ctx_.project.write(category_.file, form_->read());
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Save", e.what());
        return false;
    }
    modified_ = false;
    ctx_.refresh();
    emit message("Saved " + q(category_.file));
    emit modifiedChanged();
    return true;
}

TypesPage::TypesPage(EditorContext& context, const Category& category, QWidget* parent)
    : Page(parent), ctx_(context), category_(category), host_(adopt<QWidget>()) {
    auto& root = adopt<QVBoxLayout>(this);
    auto& header = adopt<QHBoxLayout>();
    auto& title = adopt<QLabel>("Types and effectiveness  (config/types.json)");
    QFont font = title.font();
    font.setBold(true);
    font.setPointSize(font.pointSize() + 3);
    title.setFont(font);
    auto& add = adopt<QPushButton>("New type");
    auto& revert = adopt<QPushButton>("Revert");
    auto& saveButton = adopt<QPushButton>("Save");
    header.addWidget(&title, 1);
    header.addWidget(&add);
    header.addWidget(&revert);
    header.addWidget(&saveButton);
    root.addLayout(&header);
    root.addWidget(&adopt<QLabel>("Rows attack, columns defend. Click a cell to cycle: x1, x2, x1/2, 0. Right click a header to remove a type."));
    root.addWidget(&host_, 1);
    auto& layout = adopt<QVBoxLayout>(&host_);
    layout.setContentsMargins(0, 0, 0, 0);
    connect(&add, &QPushButton::clicked, this, [this] { addType(); });
    connect(&revert, &QPushButton::clicked, this, [this] { reload(); });
    connect(&saveButton, &QPushButton::clicked, this, [this] { save(); });
    load();
}

void TypesPage::load() {
    original_ = ctx_.project.read(category_.file);
    types_.clear();
    rows_.clear();
    for (const auto& item : member(original_, "types")->asArray()) types_.push_back(member(item, "id")->asString());
    const JsonValue* eff = member(original_, "effectiveness");
    for (const auto& type : types_) {
        Row row{type, {}};
        if (eff)
            if (const JsonValue* attack = member(*eff, type))
                for (const auto& [defender, value] : attack->asObject())
                    row.entries.emplace_back(defender, value.isInteger() ? static_cast<double>(value.asInteger()) : value.asNumber());
        rows_.push_back(std::move(row));
    }
    rebuild();
}

double TypesPage::multiplier(const std::string& attacker, const std::string& defender) const {
    for (const auto& row : rows_)
        if (row.attacker == attacker)
            for (const auto& [d, v] : row.entries)
                if (d == defender) return v;
    return 1.0;
}

void TypesPage::setMultiplier(const std::string& attacker, const std::string& defender, double value) {
    for (auto& row : rows_) {
        if (row.attacker != attacker) continue;
        std::erase_if(row.entries, [&](const auto& e) { return e.first == defender; });
        if (value != 1.0) row.entries.emplace_back(defender, value);
    }
}

void TypesPage::rebuild() {
    for (QObject* child : host_.children())
        if (child->isWidgetType()) child->deleteLater();
    auto& table = adopt<QTableWidget>(static_cast<int>(types_.size()), static_cast<int>(types_.size()));
    QStringList names;
    for (const auto& t : types_) names << q(t);
    table.setHorizontalHeaderLabels(names);
    table.setVerticalHeaderLabels(names);
    table.setEditTriggers(QAbstractItemView::NoEditTriggers);
    table.horizontalHeader()->setDefaultSectionSize(54);
    table.horizontalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);
    table.verticalHeader()->setContextMenuPolicy(Qt::CustomContextMenu);

    auto paint = [this, &table](int r, int c) {
        const double value = multiplier(types_[static_cast<std::size_t>(r)], types_[static_cast<std::size_t>(c)]);
        auto& item = adopt<QTableWidgetItem>(value == 1.0 ? "" : value == 0.5 ? "1/2" : value == 0.0 ? "0" : "x2");
        item.setTextAlignment(Qt::AlignCenter);
        item.setBackground(value == 2.0 ? QColor(120, 200, 120) : value == 0.5 ? QColor(230, 150, 120) : value == 0.0 ? QColor(90, 90, 90) : QColor(250, 250, 250));
        if (value == 0.0) item.setForeground(Qt::white);
        table.setItem(r, c, &item);
    };
    for (int r = 0; r < table.rowCount(); ++r)
        for (int c = 0; c < table.columnCount(); ++c) paint(r, c);
    connect(&table, &QTableWidget::cellClicked, this, [this, paint](int r, int c) {
        const std::string a = types_[static_cast<std::size_t>(r)];
        const std::string d = types_[static_cast<std::size_t>(c)];
        const double now = multiplier(a, d);
        const double next = now == 1.0 ? 2.0 : now == 2.0 ? 0.5 : now == 0.5 ? 0.0 : 1.0;
        setMultiplier(a, d, next);
        paint(r, c);
        if (!modified_) {
            modified_ = true;
            emit modifiedChanged();
        }
    });
    auto remove = [this](int index) {
        const std::string type = types_[static_cast<std::size_t>(index)];
        if (QMessageBox::question(this, "Remove type", q("Remove type '" + type + "'? Moves and species that use it must be fixed by hand.")) == QMessageBox::Yes)
            removeType(type);
    };
    connect(table.horizontalHeader(), &QHeaderView::customContextMenuRequested, this, [remove, &table](const QPoint& p) {
        const int i = table.horizontalHeader()->logicalIndexAt(p);
        if (i >= 0) remove(i);
    });
    connect(table.verticalHeader(), &QHeaderView::customContextMenuRequested, this, [remove, &table](const QPoint& p) {
        const int i = table.verticalHeader()->logicalIndexAt(p);
        if (i >= 0) remove(i);
    });
    host_.layout()->addWidget(&table);
}

void TypesPage::addType() {
    bool ok = false;
    const QString id = QInputDialog::getText(this, "New type", "Id:", QLineEdit::Normal, {}, &ok).trimmed();
    if (!ok) return;
    if (!QRegularExpression("^[a-z][a-z0-9_]*$").match(id).hasMatch() ||
        std::ranges::find(types_, id.toStdString()) != types_.end()) {
        QMessageBox::warning(this, "New type", "Use a new id made of a-z, 0-9 and _.");
        return;
    }
    types_.push_back(id.toStdString());
    rows_.push_back(Row{id.toStdString(), {}});
    rebuild();
    modified_ = true;
    emit modifiedChanged();
}

void TypesPage::removeType(const std::string& type) {
    std::erase(types_, type);
    std::erase_if(rows_, [&](const Row& r) { return r.attacker == type; });
    for (auto& row : rows_) std::erase_if(row.entries, [&](const auto& e) { return e.first == type; });
    rebuild();
    modified_ = true;
    emit modifiedChanged();
}

void TypesPage::reload() {
    modified_ = false;
    load();
    emit modifiedChanged();
}

bool TypesPage::save() {
    try {
        JsonValue typeList = JsonValue::array();
        const JsonValue& oldTypes = *member(original_, "types");
        for (const auto& type : types_) {
            bool kept = false;
            for (const auto& item : oldTypes.asArray())
                if (member(item, "id")->asString() == type) {
                    typeList.push(item);
                    kept = true;
                }
            if (!kept) typeList.push(JsonValue::object().set("id", JsonValue::string(type)));
        }
        JsonValue eff = JsonValue::object();
        for (const auto& row : rows_) {
            if (row.entries.empty()) continue;
            JsonValue inner = JsonValue::object();
            for (const auto& [defender, value] : row.entries)
                inner.set(defender, std::floor(value) == value ? JsonValue::integer(static_cast<std::int64_t>(value)) : JsonValue::number(value));
            eff.set(row.attacker, std::move(inner));
        }
        JsonValue result = withMember(original_, "types", std::move(typeList));
        result = withMember(result, "effectiveness", std::move(eff));
        ctx_.project.write(category_.file, result);
        original_ = result;
        for (const auto& type : types_)
            for (const auto& language : ctx_.locales.languages())
                if (!ctx_.locales.text(language, "type." + type)) ctx_.locales.setText(language, "type." + type, type);
        if (ctx_.locales.modified()) ctx_.locales.save();
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Save", e.what());
        return false;
    }
    modified_ = false;
    ctx_.refresh();
    emit message("Saved " + q(category_.file));
    emit modifiedChanged();
    return true;
}

}
