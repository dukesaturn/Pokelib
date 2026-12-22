#pragma once

#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "logic/core/Command.hpp"
#include "logic/debug/DebugView.hpp"

namespace game::logic {

enum class EditKind { None, Data, Assets, Restart };

class DebugEditor {
public:
    using Translator = std::function<std::string(const std::string&)>;

    DebugEditor(std::filesystem::path dataDirectory, std::filesystem::path bindingDirectory);

    EditKind update(const Input& input);
    void accept();
    void revert();
    void setStatus(std::string status) { view_.status = std::move(status); }
    void setTranslator(Translator translator);
    const std::string& currentFile() const noexcept { return lastFile_; }
    bool typing() const noexcept { return view_.editing; }
    const DebugView& view() const noexcept { return view_; }

private:
    using Json = nlohmann::ordered_json;

    struct FileEntry {
        std::string name;
        std::filesystem::path path;
        bool asset = false;
    };
    struct Backup {
        std::filesystem::path path;
        std::optional<std::string> content;
    };
    struct Target {
        std::string file;
        Json::json_pointer pointer;
        std::string key;
        std::vector<std::string> ids;
    };
    struct Choice {
        std::string id;
        std::string name;
    };
    enum class Typing { Value, NewField, NewFile };

    void scan();
    void refresh();
    void buildTabs();
    void buildList();
    void buildForm();
    void buildQuick();
    void walk(const Json& node, const Json::json_pointer& pointer, const std::string& key, int depth);
    void push(DebugField field, const Json::json_pointer& pointer, const std::string& key,
              std::vector<std::string> ids = {});
    const std::vector<Choice>& choicesFor(const std::string& key, const std::string& current);
    std::string named(const std::string& prefix, const std::string& id) const;
    std::string label(const std::string& key) const;
    const FileEntry* find(const std::string& name) const;
    const Json& load(const std::string& name);
    EditKind save(const std::string& name, const Json& document);
    EditKind assign(int field, Json value);
    EditKind handle(const DebugAction& action);
    EditKind activate(int field);
    EditKind add(int field);
    EditKind step(int field, int amount);
    EditKind commit();
    EditKind duplicate(const std::string& name);
    EditKind erase();
    void openPicker(int field, const std::vector<Choice>& choices, bool appending);
    void filterPicker();
    void begin(Typing typing, int field, std::string initial);

    std::filesystem::path dataDirectory_;
    std::filesystem::path bindingDirectory_;
    Translator translate_;
    std::vector<FileEntry> files_;
    std::vector<std::string> listed_;
    std::vector<Target> targets_;
    std::string selected_;
    std::string loadedName_;
    Json loaded_;
    std::vector<Choice> scratch_;
    std::vector<Choice> picker_;
    std::vector<std::string> pickerIds_;
    int pickerField_ = -1;
    bool appending_ = false;
    bool confirming_ = false;
    std::vector<Backup> backups_;
    std::string lastFile_;
    Typing typing_ = Typing::Value;
    DebugView view_;
};

}
