#pragma once

#include <QObject>
#include <QWidget>

#include <filesystem>

#include "DataProject.hpp"
#include "LocaleStore.hpp"
#include "Schema.hpp"

namespace pokelib::editor {

class EditorContext : public QObject {
    Q_OBJECT

public:
    explicit EditorContext(std::filesystem::path root);

    DataProject project;
    LocaleStore locales;
    Lookups lookups;

    void refresh();
    WorldCatalog catalog() const { return project.catalog(); }

signals:
    void refreshed();
};

class Page : public QWidget {
    Q_OBJECT

public:
    using QWidget::QWidget;

    virtual bool isModified() const = 0;
    virtual bool save() = 0;
    virtual void reload() = 0;
    virtual bool canUndo() const { return false; }
    virtual bool canRedo() const { return false; }
    virtual void undo() {}
    virtual void redo() {}

signals:
    void modifiedChanged();
    void message(const QString& text);
};

}
