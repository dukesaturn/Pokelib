#pragma once

#include <memory>

#include "Categories.hpp"
#include "EditorContext.hpp"
#include "FormEditors.hpp"

namespace pokelib::editor {

class SettingsPage : public Page {
    Q_OBJECT

public:
    SettingsPage(EditorContext& context, const Category& category, QWidget* parent = nullptr);

    bool isModified() const override { return modified_; }
    bool save() override;
    void reload() override;

private:
    void build();

    EditorContext& ctx_;
    const Category& category_;
    QWidget& host_;
    std::unique_ptr<ValueEditor> form_;
    bool modified_ = false;
    bool loading_ = false;
};

class TypesPage : public Page {
    Q_OBJECT

public:
    TypesPage(EditorContext& context, const Category& category, QWidget* parent = nullptr);

    bool isModified() const override { return modified_; }
    bool save() override;
    void reload() override;

private:
    struct Row {
        std::string attacker;
        std::vector<std::pair<std::string, double>> entries;
    };

    void load();
    void rebuild();
    double multiplier(const std::string& attacker, const std::string& defender) const;
    void setMultiplier(const std::string& attacker, const std::string& defender, double value);
    void addType();
    void removeType(const std::string& type);

    EditorContext& ctx_;
    const Category& category_;
    QWidget& host_;
    core::JsonValue original_;
    std::vector<std::string> types_;
    std::vector<Row> rows_;
    bool modified_ = false;
};

}
