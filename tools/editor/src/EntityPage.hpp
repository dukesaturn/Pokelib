#pragma once

#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QTabWidget>

#include <functional>
#include <memory>
#include <optional>

#include "Categories.hpp"
#include "EditorContext.hpp"
#include "FootprintWidget.hpp"
#include "FormEditors.hpp"
#include "MapEditorWidget.hpp"

namespace pokelib::editor {

class EntityPage : public Page {
    Q_OBJECT

public:
    EntityPage(EditorContext& context, const Category& category, QWidget* parent = nullptr);

    bool isModified() const override { return modified_; }
    bool save() override;
    void reload() override;
    bool canUndo() const override { return historyPos_ > 0; }
    bool canRedo() const override { return historyPos_ + 1 < history_.size(); }
    void undo() override { stepHistory(-1); }
    void redo() override { stepHistory(1); }

private slots:
    void newEntity();
    void duplicateEntity();
    void deleteEntity();
    void listSelectionChanged();
    void filterList(const QString& text);

private:
    struct NameEdit {
        std::size_t binding;
        std::string language;
        std::reference_wrapper<QLineEdit> edit;
    };

    void refreshList(const std::string& select);
    bool confirmLeave();
    void openEntity(const std::string& id);
    void showEntity(std::string id, core::JsonValue json);
    void stepHistory(int direction);
    void recordHistory();
    void clearDetails();
    core::JsonValue collect() const;
    std::string nameKeyOf(const core::JsonValue& json) const;
    std::string askId(const QString& title);
    void markModified();
    void writeTexts(const std::string& id, const core::JsonValue& json);
    void addInteriorTab(const core::JsonValue& json);
    std::optional<std::string> interiorId(const core::JsonValue& json) const;

    EditorContext& ctx_;
    const Category& category_;
    QLineEdit& search_;
    QListWidget& list_;
    QLabel& title_;
    QTabWidget& tabs_;
    std::string currentId_;
    bool modified_ = false;
    bool loading_ = false;
    std::unique_ptr<ValueEditor> form_;
    std::vector<NameEdit> nameEdits_;
    std::optional<std::reference_wrapper<MapEditorWidget>> mapEditor_;
    std::optional<std::reference_wrapper<FootprintWidget>> footprint_;
    std::optional<std::reference_wrapper<MapEditorWidget>> interior_;
    std::string interiorMap_;
    struct Snapshot {
        core::JsonValue json;
        std::string text;
    };
    std::vector<Snapshot> history_;
    std::size_t historyPos_ = 0;
    bool restoring_ = false;
};

}
