#pragma once

#include <QTreeWidget>

#include "DocumentWidget.hpp"

namespace pokelib::editor {

class JsonTreeEditor : public DocumentWidget {
    Q_OBJECT

public:
    explicit JsonTreeEditor(const core::JsonValue& value, QWidget* parent = nullptr);

    core::JsonValue toJson() const override;
    bool isModified() const override { return modified_; }
    void markSaved() override;

private slots:
    void itemChanged(QTreeWidgetItem* item, int column);
    void showMenu(const QPoint& point);

private:
    void populate(QTreeWidgetItem& parent, const core::JsonValue& value);
    void fill(QTreeWidgetItem& item, const core::JsonValue& value);
    core::JsonValue read(const QTreeWidgetItem& item) const;
    void touch();

    QTreeWidget& tree_;
    bool modified_ = false;
    bool loading_ = true;
};

}
