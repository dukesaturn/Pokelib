#pragma once

#include <QDialog>

#include <memory>

#include "FormEditors.hpp"
#include "MapDocument.hpp"

namespace pokelib::editor {

NodePtr placementSchema(PlacementKind kind);

class PropertiesDialog : public QDialog {
    Q_OBJECT

public:
    PropertiesDialog(const QString& title, PlacementKind kind, const core::JsonValue::Object& fields, const Lookups& lookups,
                     QWidget* parent = nullptr);

    core::JsonValue::Object fields() const;

private:
    NodePtr schema_;
    std::unique_ptr<ValueEditor> editor_;
};

}
