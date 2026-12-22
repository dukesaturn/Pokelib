#include "PropertiesDialog.hpp"

#include <QDialogButtonBox>
#include <QVBoxLayout>

#include "QtOwnership.hpp"

namespace pokelib::editor {

using namespace schema;

NodePtr placementSchema(PlacementKind kind) {
    switch (kind) {
        case PlacementKind::Building:
            return object({field("building", "Building", ref("buildings")), field("x", "x", integer(0, 511)), field("y", "y", integer(0, 511)),
                           optionalField("requires", "Requires flags (prefix ! to negate)", multi("flags"))});
        case PlacementKind::Exit:
            return object({field("x", "x", integer(0, 511)), field("y", "y", integer(0, 511)), field("toMap", "Leads to map", ref("maps")),
                           field("toX", "Arrives at x", integer(0, 511)), field("toY", "Arrives at y", integer(0, 511)),
                           optionalField("requires", "Requires flags", multi("flags"))});
        case PlacementKind::Trainer:
            return object({field("trainer", "Trainer", ref("trainers")), field("x", "x", integer(0, 511)), field("y", "y", integer(0, 511)),
                           field("facing", "Facing", choice({"up", "down", "left", "right"})), field("sight", "Sight (tiles)", integer(0, 30)),
                           optionalField("setsFlags", "Flags set when defeated", multi("flags")),
                           optionalField("requires", "Requires flags", multi("flags")), optionalField("badge", "Badge awarded", text())});
        case PlacementKind::Event:
            return object({field("event", "Event id", text()), field("x", "x", integer(0, 511)), field("y", "y", integer(0, 511)),
                           field("trigger", "Trigger", choice({"step", "interact"})), optionalField("once", "Only once", boolean()),
                           optionalField("requires", "Requires flags", multi("flags"))});
        case PlacementKind::Talker:
            return object({field("id", "Id", text()), field("text", "Text key (add it in the Texts page)", text()),
                           field("x", "x", integer(0, 511)), field("y", "y", integer(0, 511)),
                           optionalField("setsFlags", "Flags set when spoken to", multi("flags")),
                           optionalField("requires", "Requires flags", multi("flags"))});
        case PlacementKind::Pickup:
            return object({field("id", "Id", text()), field("item", "Item", ref("items")),
                           field("quantity", "Quantity", integer(1, 999)), field("x", "x", integer(0, 511)),
                           field("y", "y", integer(0, 511)), optionalField("requires", "Requires flags", multi("flags"))});
    }
    return object({});
}

PropertiesDialog::PropertiesDialog(const QString& title, PlacementKind kind, const core::JsonValue::Object& fields,
                                   const Lookups& lookups, QWidget* parent)
    : QDialog(parent), schema_(placementSchema(kind)) {
    setWindowTitle(title);
    core::JsonValue value = core::JsonValue::object();
    for (const auto& [key, field] : fields) value.set(key, field);
    editor_ = makeEditor(*schema_, &value, lookups, [] {});
    auto& layout = adopt<QVBoxLayout>(this);
    layout.addWidget(&editor_->widget());
    auto& buttons = adopt<QDialogButtonBox>(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(&buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout.addWidget(&buttons);
    setMinimumWidth(420);
}

core::JsonValue::Object PropertiesDialog::fields() const { return editor_->read().asObject(); }

}
