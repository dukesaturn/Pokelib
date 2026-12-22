#pragma once

#include <QWidget>

#include <functional>
#include <memory>

#include "Schema.hpp"

namespace pokelib::editor {

using EditCallback = std::function<void()>;

class ValueEditor {
public:
    virtual ~ValueEditor() = default;

    virtual QWidget& widget() = 0;
    virtual core::JsonValue read() const = 0;
    virtual bool isEmpty() const { return false; }
};

enum class Presentation { Form, Inline };

std::unique_ptr<ValueEditor> makeEditor(const Node& node, const core::JsonValue* value, const Lookups& lookups,
                                        EditCallback onEdit, Presentation presentation = Presentation::Form);

}
