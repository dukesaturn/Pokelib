#include "FormEditors.hpp"

#include <QCheckBox>
#include <QWheelEvent>
#include <QComboBox>
#include <QCompleter>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

using core::JsonValue;

const JsonValue* memberOf(const JsonValue::Object& object, std::string_view key) {
    for (const auto& [name, value] : object)
        if (name == key) return &value;
    return nullptr;
}

QString q(const std::string& text) { return QString::fromStdString(text); }

class NoWheelSpin : public QSpinBox {
public:
    using QSpinBox::QSpinBox;

protected:
    void wheelEvent(QWheelEvent* event) override { event->ignore(); }
};

class NoWheelDouble : public QDoubleSpinBox {
public:
    using QDoubleSpinBox::QDoubleSpinBox;

protected:
    void wheelEvent(QWheelEvent* event) override { event->ignore(); }
};

class NoWheelCombo : public QComboBox {
public:
    using QComboBox::QComboBox;

protected:
    void wheelEvent(QWheelEvent* event) override { event->ignore(); }
};

class StringEditor final : public ValueEditor {
public:
    StringEditor(const Node& node, const JsonValue* value, bool readOnly, EditCallback onEdit)
        : edit_(adopt<QLineEdit>(value && value->isString() ? q(value->asString()) : QString())) {
        edit_.setReadOnly(readOnly);
        if (node.max == 1) edit_.setMaxLength(1);
        QObject::connect(&edit_, &QLineEdit::textEdited, [onEdit] { onEdit(); });
    }

    QWidget& widget() override { return edit_; }
    JsonValue read() const override { return JsonValue::string(edit_.text().toStdString()); }
    bool isEmpty() const override { return edit_.text().isEmpty(); }

private:
    QLineEdit& edit_;
};

class IntEditor final : public ValueEditor {
public:
    IntEditor(const Node& node, const JsonValue* value, EditCallback onEdit)
        : spin_(adopt<NoWheelSpin>()), original_(value && value->isInteger() ? value->asInteger() : 0) {
        spin_.setRange(static_cast<int>(node.min), static_cast<int>(node.max));
        spin_.setValue(static_cast<int>(original_));
        if (!node.unit.empty()) spin_.setSuffix(" " + q(node.unit));
        QObject::connect(&spin_, &QSpinBox::valueChanged, [onEdit](int) { onEdit(); });
    }

    QWidget& widget() override { return spin_; }
    JsonValue read() const override { return JsonValue::integer(spin_.value()); }

private:
    QSpinBox& spin_;
    std::int64_t original_;
};

class NumberEditor final : public ValueEditor {
public:
    NumberEditor(const Node& node, const JsonValue* value, EditCallback onEdit)
        : spin_(adopt<NoWheelDouble>()) {
        if (value && value->isInteger()) {
            original_ = *value;
            current_ = static_cast<double>(value->asInteger());
        } else if (value && value->isNumber()) {
            original_ = *value;
            current_ = value->asNumber();
        }
        spin_.setDecimals(3);
        spin_.setSingleStep(0.1);
        spin_.setRange(node.min, node.max);
        spin_.setValue(current_);
        QObject::connect(&spin_, &QDoubleSpinBox::valueChanged, [onEdit](double) { onEdit(); });
    }

    QWidget& widget() override { return spin_; }

    JsonValue read() const override {
        const double now = spin_.value();
        if (original_ && std::abs(now - current_) < 1e-9) return *original_;
        if (std::floor(now) == now) return JsonValue::integer(static_cast<std::int64_t>(now));
        return JsonValue::number(now);
    }

private:
    QDoubleSpinBox& spin_;
    std::optional<JsonValue> original_;
    double current_ = 0;
};

class BoolEditor final : public ValueEditor {
public:
    BoolEditor(const JsonValue* value, EditCallback onEdit) : box_(adopt<QCheckBox>()) {
        box_.setChecked(value && value->isBool() && value->asBool());
        QObject::connect(&box_, &QCheckBox::toggled, [onEdit](bool) { onEdit(); });
    }

    QWidget& widget() override { return box_; }
    JsonValue read() const override { return JsonValue::boolean(box_.isChecked()); }

private:
    QCheckBox& box_;
};

class ChoiceEditor final : public ValueEditor {
public:
    ChoiceEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit)
        : combo_(adopt<NoWheelCombo>()) {
        for (const auto& option : optionsOf(node, lookups)) combo_.addItem(q(option));
        const QString current = value && value->isString() ? q(value->asString()) : QString();
        if (!current.isEmpty() && combo_.findText(current) < 0) combo_.addItem(current);
        combo_.setCurrentText(current.isEmpty() && combo_.count() > 0 ? combo_.itemText(0) : current);
        if (node.editable) {
            combo_.setEditable(true);
            combo_.setInsertPolicy(QComboBox::NoInsert);
            combo_.completer()->setCaseSensitivity(Qt::CaseInsensitive);
        }
        QObject::connect(&combo_, &QComboBox::currentTextChanged, [onEdit](const QString&) { onEdit(); });
    }

    QWidget& widget() override { return combo_; }
    JsonValue read() const override { return JsonValue::string(combo_.currentText().toStdString()); }

private:
    QComboBox& combo_;
};

class MultiChoiceEditor final : public ValueEditor {
public:
    MultiChoiceEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit)
        : holder_(adopt<QWidget>()), nullable_(node.nullable) {
        if (value) original_ = *value;
        std::vector<std::string> selected;
        if (value && value->isString()) selected.push_back(value->asString());
        if (value && value->isArray())
            for (const auto& item : value->asArray())
                if (item.isString()) selected.push_back(item.asString());
        options_ = optionsOf(node, lookups);
        for (const auto& s : selected)
            if (std::ranges::find(options_, s) == options_.end()) options_.push_back(s);
        auto& grid = adopt<QGridLayout>(&holder_);
        grid.setContentsMargins(0, 0, 0, 0);
        int index = 0;
        for (const auto& option : options_) {
            auto& box = adopt<QCheckBox>(q(option));
            box.setChecked(std::ranges::find(selected, option) != selected.end());
            QObject::connect(&box, &QCheckBox::toggled, [onEdit](bool) { onEdit(); });
            grid.addWidget(&box, index / 4, index % 4);
            boxes_.push_back(std::ref(box));
            ++index;
        }
        if (options_.empty()) grid.addWidget(&adopt<QLabel>("(nothing to choose from yet)"), 0, 0);
    }

    QWidget& widget() override { return holder_; }

    std::vector<std::string> selection() const {
        std::vector<std::string> result;
        for (std::size_t i = 0; i < boxes_.size(); ++i)
            if (boxes_[i].get().isChecked()) result.push_back(options_[i]);
        return result;
    }

    JsonValue read() const override {
        const auto now = selection();
        if (original_) {
            std::vector<std::string> before;
            if (original_->isString()) before.push_back(original_->asString());
            if (original_->isArray())
                for (const auto& item : original_->asArray()) before.push_back(item.asString());
            auto a = before;
            auto b = now;
            std::ranges::sort(a);
            std::ranges::sort(b);
            if (a == b) return *original_;
        }
        if (now.empty() && nullable_) return JsonValue::null();
        JsonValue array = JsonValue::array();
        for (const auto& s : now) array.push(JsonValue::string(s));
        return array;
    }

    bool isEmpty() const override { return selection().empty(); }

private:
    QWidget& holder_;
    std::vector<std::string> options_;
    std::vector<std::reference_wrapper<QCheckBox>> boxes_;
    std::optional<JsonValue> original_;
    bool nullable_;
};

class ObjectEditor final : public ValueEditor {
public:
    ObjectEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit, Presentation presentation,
                 std::string ignoredKey = {})
        : root_(adopt<QWidget>()), ignoredKey_(std::move(ignoredKey)) {
        if (value && value->isObject()) original_ = value->asObject();
        const bool inlineRow = presentation == Presentation::Inline;
        QFormLayout* form = nullptr;
        QHBoxLayout* row = nullptr;
        if (inlineRow) {
            row = &adopt<QHBoxLayout>(&root_);
            row->setContentsMargins(0, 0, 0, 0);
        } else {
            form = &adopt<QFormLayout>(&root_);
            form->setContentsMargins(0, 0, 0, 0);
            form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        }
        for (const auto& field : node.fields) {
            const JsonValue* present = memberOf(original_, field.key);
            Entry entry{field, nullptr, nullptr};
            if (field.hidden) {
                entries_.push_back(std::move(entry));
                continue;
            }
            const bool nested = field.node->kind == NodeKind::Object || field.node->kind == NodeKind::List ||
                                field.node->kind == NodeKind::Map || field.node->kind == NodeKind::MultiChoice;
            const bool toggled = field.optional && !(field.node->kind == NodeKind::List || field.node->kind == NodeKind::Map ||
                                                     field.node->kind == NodeKind::MultiChoice);
            JsonValue fallback;
            const JsonValue* initial = present;
            if (!initial) {
                fallback = defaultValue(*field.node, lookups);
                initial = &fallback;
            }
            const Presentation childPresentation = inlineRow && !nested ? Presentation::Inline : Presentation::Form;
            auto editorPtr = makeEditor(*field.node, initial, lookups, onEdit, childPresentation);
            QWidget& editorWidget = editorPtr->widget();
            if (field.readOnly) editorWidget.setEnabled(false);

            QWidget* labelWidget = nullptr;
            if (toggled) {
                auto& check = adopt<QCheckBox>(q(field.label));
                check.setChecked(present != nullptr);
                editorWidget.setEnabled(present != nullptr);
                QObject::connect(&check, &QCheckBox::toggled, [&editorWidget, onEdit](bool on) {
                    editorWidget.setEnabled(on);
                    onEdit();
                });
                entry.toggle = &check;
                labelWidget = &check;
            } else {
                labelWidget = &adopt<QLabel>(q(field.label) + (inlineRow ? ":" : ""));
            }
            if (inlineRow) {
                row->addWidget(labelWidget);
                row->addWidget(&editorWidget, nested ? 1 : 0);
            } else if (nested) {
                form->addRow(labelWidget);
                form->addRow(&editorWidget);
            } else {
                form->addRow(labelWidget, &editorWidget);
            }
            entry.editor = std::move(editorPtr);
            entries_.push_back(std::move(entry));
        }
        if (inlineRow) row->addStretch(1);
    }

    QWidget& widget() override { return root_; }

    JsonValue read() const override {
        JsonValue::Object result;
        auto produced = [&](const Entry& e, JsonValue& out) {
            if (!e.editor) return false;
            if (e.toggle && !e.toggle->isChecked()) return false;
            const bool collection = e.field.node->kind == NodeKind::List || e.field.node->kind == NodeKind::Map ||
                                    e.field.node->kind == NodeKind::MultiChoice;
            const bool wasPresent = memberOf(original_, e.field.key) != nullptr;
            if (e.field.optional && collection && e.editor->isEmpty() && !wasPresent) return false;
            out = e.editor->read();
            return true;
        };
        for (const auto& [key, value] : original_) {
            if (key == ignoredKey_) {
                result.emplace_back(key, value);
                continue;
            }
            const auto it = std::ranges::find_if(entries_, [&](const Entry& e) { return e.field.key == key; });
            if (it == entries_.end() || !it->editor) {
                result.emplace_back(key, value);
                continue;
            }
            JsonValue out;
            if (produced(*it, out)) result.emplace_back(key, std::move(out));
        }
        for (const auto& e : entries_) {
            if (memberOf(original_, e.field.key)) continue;
            JsonValue out;
            if (produced(e, out)) result.emplace_back(e.field.key, std::move(out));
        }
        JsonValue object = JsonValue::object();
        for (auto& [key, value] : result) object.set(key, std::move(value));
        return object;
    }

private:
    struct Entry {
        Field field;
        std::unique_ptr<ValueEditor> editor;
        QCheckBox* toggle;
    };

    QWidget& root_;
    JsonValue::Object original_;
    std::string ignoredKey_;
    std::vector<Entry> entries_;
};

class ListEditor final : public ValueEditor {
public:
    ListEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit)
        : holder_(adopt<QWidget>()), node_(node), lookups_(lookups), onEdit_(std::move(onEdit)) {
        auto& layout = adopt<QVBoxLayout>(&holder_);
        layout.setContentsMargins(0, 0, 0, 0);
        if (node.layout == ListLayout::Inline) {
            std::string text;
            if (value && value->isArray())
                for (const auto& item : value->asArray()) {
                    if (!text.empty()) text += ", ";
                    text += item.isInteger() ? std::to_string(item.asInteger()) : item.isString() ? item.asString() : std::string();
                }
            line_ = &adopt<QLineEdit>(q(text));
            line_->setPlaceholderText("comma separated");
            QObject::connect(line_, &QLineEdit::textEdited, [this](const QString&) { onEdit_(); });
            if (value) original_ = *value;
            layout.addWidget(line_);
            return;
        }
        rows_ = &adopt<QVBoxLayout>();
        rows_->setSpacing(4);
        layout.addLayout(rows_);
        if (value && value->isArray())
            for (const auto& item : value->asArray()) addItem(&item);
        auto& add = adopt<QPushButton>("+ Add");
        add.setMaximumWidth(120);
        QObject::connect(&add, &QPushButton::clicked, [this] {
            addItem(nullptr);
            onEdit_();
        });
        layout.addWidget(&add);
    }

    QWidget& widget() override { return holder_; }

    bool isEmpty() const override { return line_ ? line_->text().trimmed().isEmpty() : items_.empty(); }

    JsonValue read() const override {
        JsonValue array = JsonValue::array();
        if (line_) {
            for (const QString& part : line_->text().split(',', Qt::SkipEmptyParts)) {
                const QString trimmed = part.trimmed();
                if (node_.item->kind == NodeKind::Int) array.push(JsonValue::integer(trimmed.toLongLong()));
                else array.push(JsonValue::string(trimmed.toStdString()));
            }
            return array;
        }
        for (const auto& item : items_) array.push(item->editor->read());
        return array;
    }

private:
    struct Item {
        std::unique_ptr<ValueEditor> editor;
        QWidget* frame = nullptr;
    };

    void addItem(const JsonValue* value) {
        JsonValue fallback;
        if (!value) {
            fallback = defaultValue(*node_.item, lookups_);
            value = &fallback;
        }
        const bool cards = node_.layout == ListLayout::Cards;
        auto item = std::make_unique<Item>();
        item->editor = makeEditor(*node_.item, value, lookups_, onEdit_, cards ? Presentation::Form : Presentation::Inline);
        QWidget* frame = nullptr;
        if (cards) {
            auto& box = adopt<QGroupBox>();
            auto& layout = adopt<QVBoxLayout>(&box);
            layout.addWidget(&item->editor->widget());
            auto& bar = adopt<QHBoxLayout>();
            bar.addStretch(1);
            auto& up = adopt<QPushButton>("Move up");
            auto& down = adopt<QPushButton>("Move down");
            auto& remove = adopt<QPushButton>("Remove");
            bar.addWidget(&up);
            bar.addWidget(&down);
            bar.addWidget(&remove);
            layout.addLayout(&bar);
            frame = &box;
            Item* raw = item.get();
            QObject::connect(&remove, &QPushButton::clicked, [this, raw] { removeItem(*raw); });
            QObject::connect(&up, &QPushButton::clicked, [this, raw] { moveItem(*raw, -1); });
            QObject::connect(&down, &QPushButton::clicked, [this, raw] { moveItem(*raw, 1); });
        } else {
            auto& row = adopt<QWidget>();
            auto& layout = adopt<QHBoxLayout>(&row);
            layout.setContentsMargins(0, 0, 0, 0);
            layout.addWidget(&item->editor->widget(), 1);
            auto& remove = adopt<QPushButton>("x");
            remove.setMaximumWidth(28);
            layout.addWidget(&remove);
            frame = &row;
            Item* raw = item.get();
            QObject::connect(&remove, &QPushButton::clicked, [this, raw] { removeItem(*raw); });
        }
        item->frame = frame;
        rows_->addWidget(frame);
        items_.push_back(std::move(item));
        renumber();
    }

    void renumber() {
        if (node_.layout != ListLayout::Cards) return;
        for (std::size_t i = 0; i < items_.size(); ++i)
            if (auto* box = qobject_cast<QGroupBox*>(items_[i]->frame)) box->setTitle(QString("#%1").arg(i + 1));
    }

    void removeItem(Item& target) {
        const auto it = std::ranges::find_if(items_, [&](const auto& i) { return i.get() == &target; });
        if (it == items_.end()) return;
        QWidget* frame = (*it)->frame;
        frame->hide();
        rows_->removeWidget(frame);
        frame->deleteLater();
        items_.erase(it);
        renumber();
        onEdit_();
    }

    void moveItem(Item& target, int delta) {
        const auto it = std::ranges::find_if(items_, [&](const auto& i) { return i.get() == &target; });
        if (it == items_.end()) return;
        const auto index = static_cast<int>(it - items_.begin());
        const int to = index + delta;
        if (to < 0 || to >= static_cast<int>(items_.size())) return;
        std::swap(items_[static_cast<std::size_t>(index)], items_[static_cast<std::size_t>(to)]);
        for (auto& item : items_) rows_->removeWidget(item->frame);
        for (auto& item : items_) rows_->addWidget(item->frame);
        renumber();
        onEdit_();
    }

    QWidget& holder_;
    const Node& node_;
    const Lookups& lookups_;
    EditCallback onEdit_;
    QVBoxLayout* rows_ = nullptr;
    QLineEdit* line_ = nullptr;
    std::optional<JsonValue> original_;
    std::vector<std::unique_ptr<Item>> items_;
};

class MapEditor final : public ValueEditor {
public:
    MapEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit)
        : holder_(adopt<QWidget>()), node_(node), lookups_(lookups), onEdit_(std::move(onEdit)) {
        auto& layout = adopt<QVBoxLayout>(&holder_);
        layout.setContentsMargins(0, 0, 0, 0);
        rows_ = &adopt<QVBoxLayout>();
        rows_->setSpacing(4);
        layout.addLayout(rows_);
        if (value && value->isObject())
            for (const auto& [key, item] : value->asObject()) addRow(key, &item);
        auto& add = adopt<QPushButton>("+ Add");
        add.setMaximumWidth(120);
        QObject::connect(&add, &QPushButton::clicked, [this] {
            addRow(nextKey(), nullptr);
            onEdit_();
        });
        layout.addWidget(&add);
    }

    QWidget& widget() override { return holder_; }
    bool isEmpty() const override { return rows_items_.empty(); }

    JsonValue read() const override {
        JsonValue object = JsonValue::object();
        for (const auto& row : rows_items_) object.set(row->key(), row->editor->read());
        return object;
    }

private:
    struct Row {
        std::unique_ptr<ValueEditor> editor;
        QWidget* frame = nullptr;
        QComboBox* combo = nullptr;
        QLineEdit* line = nullptr;

        std::string key() const { return combo ? combo->currentText().toStdString() : line->text().toStdString(); }
    };

    std::string nextKey() const {
        if (!node_.keySource.empty()) {
            const auto it = lookups_.find(node_.keySource);
            if (it != lookups_.end())
                for (const auto& option : it->second) {
                    const bool used = std::ranges::any_of(rows_items_, [&](const auto& r) { return r->key() == option; });
                    if (!used) return option;
                }
            return {};
        }
        for (int i = 1;; ++i) {
            const std::string candidate = "new_" + std::to_string(i);
            const bool used = std::ranges::any_of(rows_items_, [&](const auto& r) { return r->key() == candidate; });
            if (!used) return candidate;
        }
    }

    void addRow(const std::string& key, const JsonValue* value) {
        JsonValue fallback;
        if (!value) {
            fallback = defaultValue(*node_.item, lookups_);
            value = &fallback;
        }
        auto row = std::make_unique<Row>();
        auto& frame = adopt<QWidget>();
        auto& layout = adopt<QHBoxLayout>(&frame);
        layout.setContentsMargins(0, 0, 0, 0);
        const bool nested = node_.item->kind == NodeKind::Object || node_.item->kind == NodeKind::List || node_.item->kind == NodeKind::Map;
        if (!node_.keySource.empty()) {
            auto& combo = adopt<NoWheelCombo>();
            const auto it = lookups_.find(node_.keySource);
            if (it != lookups_.end())
                for (const auto& option : it->second) combo.addItem(q(option));
            if (combo.findText(q(key)) < 0) combo.addItem(q(key));
            combo.setCurrentText(q(key));
            QObject::connect(&combo, &QComboBox::currentTextChanged, [this](const QString&) { onEdit_(); });
            layout.addWidget(&combo, 0, nested ? Qt::AlignTop : Qt::Alignment());
            row->combo = &combo;
        } else {
            auto& line = adopt<QLineEdit>(q(key));
            line.setMaximumWidth(220);
            QObject::connect(&line, &QLineEdit::textEdited, [this](const QString&) { onEdit_(); });
            layout.addWidget(&line, 0, nested ? Qt::AlignTop : Qt::Alignment());
            row->line = &line;
        }
        row->editor = makeEditor(*node_.item, value, lookups_, onEdit_, nested ? Presentation::Form : Presentation::Inline);
        layout.addWidget(&row->editor->widget(), 1);
        auto& remove = adopt<QPushButton>("x");
        remove.setMaximumWidth(28);
        layout.addWidget(&remove, 0, Qt::AlignTop);
        row->frame = &frame;
        Row* raw = row.get();
        QObject::connect(&remove, &QPushButton::clicked, [this, raw] {
            const auto it = std::ranges::find_if(rows_items_, [&](const auto& r) { return r.get() == raw; });
            if (it == rows_items_.end()) return;
            QWidget* frame = (*it)->frame;
            frame->hide();
            rows_->removeWidget(frame);
            frame->deleteLater();
            rows_items_.erase(it);
            onEdit_();
        });
        rows_->addWidget(&frame);
        rows_items_.push_back(std::move(row));
    }

    QWidget& holder_;
    const Node& node_;
    const Lookups& lookups_;
    EditCallback onEdit_;
    QVBoxLayout* rows_ = nullptr;
    std::vector<std::unique_ptr<Row>> rows_items_;
};

class VariantEditor final : public ValueEditor {
public:
    VariantEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit, Presentation presentation)
        : holder_(adopt<QWidget>()), node_(node), lookups_(lookups), onEdit_(std::move(onEdit)), presentation_(presentation),
          combo_(adopt<NoWheelCombo>()) {
        auto& layout = adopt<QVBoxLayout>(&holder_);
        layout.setContentsMargins(0, 0, 0, 0);
        for (const auto& [name, alt] : node.alternatives) combo_.addItem(q(name));
        std::string current = node.alternatives.front().first;
        if (value && value->isObject())
            if (const JsonValue* tag = memberOf(value->asObject(), node.tag); tag && tag->isString()) current = tag->asString();
        combo_.setCurrentText(q(current));
        layout.addWidget(&combo_);
        body_ = &adopt<QVBoxLayout>();
        layout.addLayout(body_);
        build(current, value);
        QObject::connect(&combo_, &QComboBox::currentTextChanged, [this](const QString& name) {
            build(name.toStdString(), nullptr);
            onEdit_();
        });
    }

    QWidget& widget() override { return holder_; }

    JsonValue read() const override {
        JsonValue sub = body_editor_->read();
        JsonValue object = JsonValue::object();
        bool hasTag = false;
        for (const auto& [key, value] : sub.asObject())
            if (key == node_.tag) hasTag = true;
        if (!hasTag) object.set(node_.tag, JsonValue::string(combo_.currentText().toStdString()));
        for (const auto& [key, value] : sub.asObject()) object.set(key, value);
        return object;
    }

private:
    void build(const std::string& name, const JsonValue* value) {
        if (body_editor_) {
            body_editor_->widget().hide();
            body_->removeWidget(&body_editor_->widget());
            body_editor_->widget().deleteLater();
            body_editor_.reset();
        }
        const auto it = std::ranges::find_if(node_.alternatives, [&](const auto& a) { return a.first == name; });
        const Node& alt = *it->second;
        JsonValue fallback;
        bool keepOriginal = value && value->isObject();
        if (keepOriginal) {
            const JsonValue* tag = memberOf(value->asObject(), node_.tag);
            keepOriginal = tag && tag->isString() && tag->asString() == name;
        }
        if (!keepOriginal) {
            fallback = defaultValue(alt, lookups_);
            value = &fallback;
        }
        body_editor_ = std::make_unique<ObjectEditor>(alt, value, lookups_, onEdit_, presentation_, node_.tag);
        body_->addWidget(&body_editor_->widget());
    }

    QWidget& holder_;
    const Node& node_;
    const Lookups& lookups_;
    EditCallback onEdit_;
    Presentation presentation_;
    QComboBox& combo_;
    QVBoxLayout* body_ = nullptr;
    std::unique_ptr<ValueEditor> body_editor_;
};

}

std::unique_ptr<ValueEditor> makeEditor(const Node& node, const JsonValue* value, const Lookups& lookups, EditCallback onEdit,
                                        Presentation presentation) {
    switch (node.kind) {
        case NodeKind::String: return std::make_unique<StringEditor>(node, value, false, std::move(onEdit));
        case NodeKind::Int: return std::make_unique<IntEditor>(node, value, std::move(onEdit));
        case NodeKind::Number: return std::make_unique<NumberEditor>(node, value, std::move(onEdit));
        case NodeKind::Bool: return std::make_unique<BoolEditor>(value, std::move(onEdit));
        case NodeKind::Choice: return std::make_unique<ChoiceEditor>(node, value, lookups, std::move(onEdit));
        case NodeKind::MultiChoice: return std::make_unique<MultiChoiceEditor>(node, value, lookups, std::move(onEdit));
        case NodeKind::Object: return std::make_unique<ObjectEditor>(node, value, lookups, std::move(onEdit), presentation);
        case NodeKind::List: return std::make_unique<ListEditor>(node, value, lookups, std::move(onEdit));
        case NodeKind::Map: return std::make_unique<MapEditor>(node, value, lookups, std::move(onEdit));
        case NodeKind::Variant: return std::make_unique<VariantEditor>(node, value, lookups, std::move(onEdit), presentation);
    }
    return nullptr;
}

}
