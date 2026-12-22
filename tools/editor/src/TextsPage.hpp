#pragma once

#include <QCheckBox>
#include <QLineEdit>
#include <QListWidget>
#include <QTableWidget>

#include "EditorContext.hpp"
#include "JsonTreeEditor.hpp"

namespace pokelib::editor {

class TextsPage : public Page {
    Q_OBJECT

public:
    explicit TextsPage(EditorContext& context, QWidget* parent = nullptr);

    bool isModified() const override { return ctx_.locales.modified(); }
    bool save() override;
    void reload() override;

private:
    void fill();
    void addKey();
    void addLanguage();

    EditorContext& ctx_;
    QLineEdit& filter_;
    QCheckBox& missing_;
    QTableWidget& table_;
    bool filling_ = false;
};

class RawPage : public Page {
    Q_OBJECT

public:
    explicit RawPage(EditorContext& context, QWidget* parent = nullptr);

    bool isModified() const override { return editor_ && editor_->isModified(); }
    bool save() override;
    void reload() override;

private:
    void open(const QString& file);

    EditorContext& ctx_;
    QListWidget& files_;
    QWidget& host_;
    DocumentWidget* editor_ = nullptr;
    std::string current_;
};

}
