#include "JsonTreeEditor.hpp"

#include <QHeaderView>
#include <QInputDialog>
#include <QMenu>
#include <QVBoxLayout>

#include "JsonConvert.hpp"
#include "QtOwnership.hpp"

namespace pokelib::editor {

namespace {

enum Role { TypeRole = Qt::UserRole + 1 };

QString typeName(const core::JsonValue& value) {
    if (value.isNull()) return "null";
    if (value.isBool()) return "bool";
    if (value.isInteger()) return "int";
    if (value.isNumber()) return "number";
    if (value.isString()) return "string";
    if (value.isArray()) return "array";
    return "object";
}

QString scalarText(const core::JsonValue& value) {
    if (value.isBool()) return value.asBool() ? "true" : "false";
    if (value.isInteger()) return QString::number(value.asInteger());
    if (value.isNumber()) return QString::number(value.asNumber(), 'g', 12);
    if (value.isString()) return QString::fromStdString(value.asString());
    return {};
}

bool isContainer(const QString& type) { return type == "array" || type == "object"; }

core::JsonValue scalarFrom(const QString& type, const QString& text) {
    if (type == "bool") return core::JsonValue::boolean(text.trimmed().toLower() == "true");
    if (type == "int") return core::JsonValue::integer(text.trimmed().toLongLong());
    if (type == "number") return core::JsonValue::number(text.trimmed().toDouble());
    if (type == "string") return core::JsonValue::string(text.toStdString());
    return core::JsonValue::null();
}

core::JsonValue defaultFor(const QString& type) {
    if (type == "bool") return core::JsonValue::boolean(false);
    if (type == "int") return core::JsonValue::integer(0);
    if (type == "number") return core::JsonValue::number(0.0);
    if (type == "string") return core::JsonValue::string("");
    if (type == "array") return core::JsonValue::array();
    if (type == "object") return core::JsonValue::object();
    return core::JsonValue::null();
}

}

JsonTreeEditor::JsonTreeEditor(const core::JsonValue& value, QWidget* parent)
    : DocumentWidget(parent), tree_(adopt<QTreeWidget>()) {
    auto& layout = adopt<QVBoxLayout>(this);
    layout.setContentsMargins(0, 0, 0, 0);
    layout.addWidget(&tree_);
    tree_.setColumnCount(3);
    tree_.setHeaderLabels({"Key", "Value", "Type"});
    tree_.header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tree_.setContextMenuPolicy(Qt::CustomContextMenu);
    tree_.setAlternatingRowColors(true);

    auto& root = adopt<QTreeWidgetItem>(&tree_);
    root.setText(0, "(root)");
    fill(root, value);
    tree_.expandToDepth(1);
    loading_ = false;

    connect(&tree_, &QTreeWidget::itemChanged, this, &JsonTreeEditor::itemChanged);
    connect(&tree_, &QTreeWidget::customContextMenuRequested, this, &JsonTreeEditor::showMenu);
}

void JsonTreeEditor::fill(QTreeWidgetItem& item, const core::JsonValue& value) {
    const QString type = typeName(value);
    item.setData(2, TypeRole, type);
    item.setText(2, type);
    if (isContainer(type)) {
        item.setText(1, {});
        item.setFlags(item.flags() & ~Qt::ItemIsEditable);
        populate(item, value);
    } else {
        item.setText(1, scalarText(value));
        item.setFlags(item.flags() | Qt::ItemIsEditable);
    }
}

void JsonTreeEditor::populate(QTreeWidgetItem& parent, const core::JsonValue& value) {
    auto addChild = [&](const QString& key, const core::JsonValue& child) {
        auto& item = adopt<QTreeWidgetItem>(&parent);
        item.setText(0, key);
        fill(item, child);
    };
    if (value.isArray()) {
        int index = 0;
        for (const auto& child : value.asArray()) addChild(QString::number(index++), child);
    } else {
        for (const auto& [key, child] : value.asObject()) addChild(QString::fromStdString(key), child);
    }
}

core::JsonValue JsonTreeEditor::read(const QTreeWidgetItem& item) const {
    const QString type = item.data(2, TypeRole).toString();
    if (type == "array") {
        core::JsonValue array = core::JsonValue::array();
        for (int i = 0; i < item.childCount(); ++i) array.push(read(*item.child(i)));
        return array;
    }
    if (type == "object") {
        core::JsonValue object = core::JsonValue::object();
        for (int i = 0; i < item.childCount(); ++i)
            object.set(item.child(i)->text(0).toStdString(), read(*item.child(i)));
        return object;
    }
    return scalarFrom(type, item.text(1));
}

core::JsonValue JsonTreeEditor::toJson() const { return read(*tree_.topLevelItem(0)); }

void JsonTreeEditor::markSaved() {
    modified_ = false;
    emit modifiedChanged();
}

void JsonTreeEditor::touch() {
    if (loading_) return;
    modified_ = true;
    emit modifiedChanged();
}

void JsonTreeEditor::itemChanged(QTreeWidgetItem* item, int column) {
    if (loading_ || !item) return;
    if (column == 0 && item->parent() && item->parent()->data(2, TypeRole).toString() == "object")
        item->setFlags(item->flags());
    touch();
}

void JsonTreeEditor::showMenu(const QPoint& point) {
    QTreeWidgetItem* item = tree_.itemAt(point);
    if (!item) return;
    const QString type = item->data(2, TypeRole).toString();
    QMenu menu;
    QAction* addMember = nullptr;
    QAction* remove = nullptr;
    if (type == "object") addMember = menu.addAction("Add member...");
    if (type == "array") menu.addAction("Add element...");
    if (item->parent()) remove = menu.addAction("Remove");
    if (menu.isEmpty()) return;
    QAction* chosen = menu.exec(tree_.viewport()->mapToGlobal(point));
    if (!chosen) return;

    if (chosen == remove) {
        delete item;
        touch();
        return;
    }
    const QStringList types{"string", "int", "number", "bool", "array", "object", "null"};
    bool ok = false;
    QString key = QString::number(item->childCount());
    if (chosen == addMember) {
        key = QInputDialog::getText(&tree_, "Add member", "Key:", QLineEdit::Normal, {}, &ok).trimmed();
        if (!ok || key.isEmpty()) return;
        for (int i = 0; i < item->childCount(); ++i)
            if (item->child(i)->text(0) == key) return;
    }
    const QString chosenType = QInputDialog::getItem(&tree_, "Type", "Value type:", types, 0, false, &ok);
    if (!ok) return;
    loading_ = true;
    auto& child = adopt<QTreeWidgetItem>(item);
    child.setText(0, key);
    fill(child, defaultFor(chosenType));
    item->setExpanded(true);
    loading_ = false;
    touch();
}

}
