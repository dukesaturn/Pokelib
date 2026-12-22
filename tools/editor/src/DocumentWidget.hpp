#pragma once

#include <QWidget>

#include "pokelib/core/CoreServices.hpp"

namespace pokelib::editor {

class DocumentWidget : public QWidget {
    Q_OBJECT

public:
    using QWidget::QWidget;

    virtual core::JsonValue toJson() const = 0;
    virtual bool isModified() const = 0;
    virtual void markSaved() = 0;

signals:
    void modifiedChanged();
};

}
