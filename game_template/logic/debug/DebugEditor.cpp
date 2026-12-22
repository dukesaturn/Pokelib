#include "logic/debug/DebugEditor.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace game::logic {
namespace {

using Json = nlohmann::ordered_json;

struct Category {
    const char* label;
    const char* prefix;
};

constexpr std::array<Category, 14> kCategories{{
    {"ui.debug_quick", ""},
    {"ui.debug_newgame", "data/config/newgame.json"},
    {"ui.debug_species", "data/species/"},
    {"ui.debug_moves", "data/moves/"},
    {"ui.debug_items", "data/items/"},
    {"ui.debug_abilities", "data/abilities/"},
    {"ui.debug_trainers", "data/trainers/"},
    {"ui.debug_maps", "data/maps/"},
    {"ui.debug_buildings", "data/buildings/"},
    {"ui.debug_shops", "data/shops/"},
    {"ui.debug_quests", "data/quests/"},
    {"ui.debug_rules", "data/config/"},
    {"ui.debug_assets", "assets/bindings/"},
    {"ui.debug_texts", "data/locales/"},
}};

constexpr const char* kSky = "assets/bindings/sky.json";
constexpr const char* kStart = "data/config/newgame.json";
constexpr const char* kClient = "data/config/client.json";

constexpr std::array<int, 5> kHours{-1, 7, 12, 18, 22};
constexpr std::array<const char*, 6> kWeathers{"auto", "clear", "cloudy", "rain", "snow", "fog"};

std::string readFile(const std::filesystem::path& file) {
    std::ifstream stream(file, std::ios::binary);
    if (!stream) throw std::runtime_error("cannot read " + file.string());
    return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
}

void writeFile(const std::filesystem::path& file, const std::string& content) {
    std::ofstream stream(file, std::ios::binary | std::ios::trunc);
    stream << content;
    if (!stream) throw std::runtime_error("cannot write " + file.string());
}

std::string lower(std::string text) {
    std::ranges::transform(text, text.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}

bool matches(const std::string& text, const std::string& filter) {
    return filter.empty() || lower(text).find(lower(filter)) != std::string::npos;
}

void eraseLast(std::string& text) {
    while (!text.empty()) {
        const auto byte = static_cast<unsigned char>(text.back());
        text.pop_back();
        if ((byte & 0xC0U) != 0x80U) break;
    }
}

Json parseValue(const std::string& text) {
    auto parsed = Json::parse(text, nullptr, false);
    return parsed.is_discarded() ? Json(text) : parsed;
}

std::string shown(const Json& value) {
    return value.is_string() ? value.get<std::string>() : value.dump();
}

std::string sourceOf(const std::string& key) {
    constexpr std::array<std::pair<const char*, const char*>, 18> kSources{{{"species", "species"},
                                                                          {"to", "species"},
                                                                          {"move", "moves"},
                                                                          {"moves", "moves"},
                                                                          {"machines", "moves"},
                                                                          {"eggMoves", "moves"},
                                                                          {"tutor", "moves"},
                                                                          {"item", "items"},
                                                                          {"heldItem", "items"},
                                                                          {"bag", "items"},
                                                                          {"ability", "abilities"},
                                                                          {"abilities", "abilities"},
                                                                          {"type", "types"},
                                                                          {"types", "types"},
                                                                          {"nature", "natures"},
                                                                          {"map", "maps"},
                                                                          {"building", "buildings"},
                                                                          {"trainer", "trainers"}}};
    for (const auto& [name, source] : kSources)
        if (key == name) return source;
    return {};
}

std::string prefixOf(const std::string& source) {
    if (source == "species") return "species.";
    if (source == "moves") return "move.";
    if (source == "items") return "item.";
    if (source == "abilities") return "ability.";
    if (source == "types") return "type.";
    if (source == "natures") return "nature.";
    if (source == "maps") return "map.name.";
    if (source == "buildings") return "building.name.";
    if (source == "trainers") return "trainer.name.";
    return {};
}

}

DebugEditor::DebugEditor(std::filesystem::path dataDirectory, std::filesystem::path bindingDirectory)
    : dataDirectory_(std::move(dataDirectory)), bindingDirectory_(std::move(bindingDirectory)),
      translate_([](const std::string& key) { return key; }) {
    scan();
}

void DebugEditor::setTranslator(Translator translator) {
    translate_ = std::move(translator);
    refresh();
}

void DebugEditor::scan() {
    files_.clear();
    const auto add = [this](const std::filesystem::path& root, const std::string& prefix, bool asset) {
        for (const auto& entry : std::filesystem::recursive_directory_iterator(root)) {
            if (!entry.is_regular_file() || entry.path().extension() != ".json") continue;
            files_.push_back({prefix + std::filesystem::relative(entry.path(), root).generic_string(), entry.path(),
                              asset});
        }
    };
    add(dataDirectory_, "data/", false);
    add(bindingDirectory_, "assets/bindings/", true);
    std::ranges::sort(files_, {}, &FileEntry::name);
    loadedName_.clear();
}

const DebugEditor::FileEntry* DebugEditor::find(const std::string& name) const {
    const auto found = std::ranges::find(files_, name, &FileEntry::name);
    return found != files_.end() ? &*found : nullptr;
}

const Json& DebugEditor::load(const std::string& name) {
    if (loadedName_ != name) {
        const FileEntry* entry = find(name);
        if (!entry) throw std::runtime_error("missing " + name);
        loaded_ = Json::parse(readFile(entry->path));
        loadedName_ = name;
    }
    return loaded_;
}

std::string DebugEditor::named(const std::string& prefix, const std::string& id) const {
    if (prefix.empty()) return id;
    const std::string key = prefix + id;
    const std::string text = translate_(key);
    return text == key ? id : text;
}

std::string DebugEditor::label(const std::string& key) const {
    const std::string full = "ui.debug_f_" + key;
    const std::string text = translate_(full);
    return text == full ? key : text;
}

const std::vector<DebugEditor::Choice>& DebugEditor::choicesFor(const std::string& key, const std::string& current) {
    scratch_.clear();
    const auto fixed = [this](std::initializer_list<const char*> ids) {
        for (const char* id : ids) scratch_.push_back({id, label(id)});
    };
    const std::string source = sourceOf(key);
    if (key == "facing") fixed({"up", "down", "left", "right"});
    else if (key == "gender") fixed({"male", "female"});
    else if (key == "category") fixed({"physical", "special", "status"});
    else if (key == "language") fixed({"it", "en"});
    else if (source == "types" || source == "natures") {
        const auto* entry = find("data/config/" + source + ".json");
        if (entry) {
            const auto document = Json::parse(readFile(entry->path));
            for (const auto& item : document.at(source))
                if (item.contains("id"))
                    scratch_.push_back({item["id"], named(prefixOf(source), item["id"])});
        }
    } else if (!source.empty()) {
        const std::string folder = "data/" + source + "/";
        for (const auto& file : files_)
            if (file.name.starts_with(folder)) {
                const std::string id = file.path.stem().string();
                scratch_.push_back({id, named(prefixOf(source), id)});
            }
    }
    if (!current.empty() && std::ranges::find(scratch_, current, &Choice::id) == scratch_.end()) scratch_.clear();
    return scratch_;
}

void DebugEditor::buildTabs() {
    view_.tabs.clear();
    for (const Category& category : kCategories) view_.tabs.push_back(translate_(category.label));
    view_.title = translate_("ui.debug_title");
    view_.help = translate_("ui.debug_help");
    view_.searchLabel = translate_("ui.debug_search");
    view_.addLabel = translate_("ui.debug_add");
    view_.duplicateLabel = translate_("ui.debug_duplicate");
    view_.deleteLabel = translate_(confirming_ ? "ui.debug_sure" : "ui.debug_delete");
    view_.closeLabel = translate_("ui.debug_close");
}

void DebugEditor::buildList() {
    view_.items.clear();
    view_.item = -1;
    listed_.clear();
    const std::string prefix = kCategories[static_cast<std::size_t>(view_.tab)].prefix;
    view_.listTitle = view_.tabs[static_cast<std::size_t>(view_.tab)];
    if (view_.quick) return;
    std::string source;
    if (prefix.starts_with("data/")) source = prefix.substr(5, prefix.size() - 6);
    for (const auto& file : files_) {
        if (!file.name.starts_with(prefix)) continue;
        const std::string id = file.path.stem().string();
        const std::string name = named(prefixOf(source), id);
        if (!matches(name + " " + id, view_.listFilter)) continue;
        listed_.push_back(file.name);
        view_.items.push_back({name, name == id ? std::string{} : id});
    }
    auto selected = std::ranges::find(listed_, selected_);
    if (selected == listed_.end() && !listed_.empty()) {
        selected_ = listed_.front();
        selected = listed_.begin();
    }
    if (selected != listed_.end()) view_.item = static_cast<int>(selected - listed_.begin());
    else selected_.clear();
}

void DebugEditor::push(DebugField field, const Json::json_pointer& pointer, const std::string& key,
                       std::vector<std::string> ids) {
    view_.fields.push_back(std::move(field));
    targets_.push_back({selected_, pointer, key, std::move(ids)});
}

void DebugEditor::walk(const Json& node, const Json::json_pointer& pointer, const std::string& key, int depth) {
    const bool list = node.is_array();
    std::size_t index = 0;
    for (const auto& [name, value] : node.items()) {
        const auto child = list ? pointer / index : pointer / name;
        const std::string childKey = list ? key : name;
        std::string title;
        if (list) title = label(key) + " " + std::to_string(index + 1);
        else if (key == "bag") title = named("item.", name);
        else title = label(name);
        ++index;
        DebugField field;
        field.label = title;
        field.depth = depth;
        field.removable = list || key == "bag";
        if (value.is_structured()) {
            field.kind = DebugFieldKind::Section;
            field.addable = value.is_array() || childKey == "bag" || value.is_object();
            if (value.is_object())
                for (const char* id : {"species", "move", "item", "id", "building", "trainer"})
                    if (value.contains(id) && value[id].is_string()) {
                        field.value = named(prefixOf(sourceOf(id)), value[id].get<std::string>());
                        break;
                    }
            push(std::move(field), child, childKey);
            walk(value, child, childKey, depth + 1);
            continue;
        }
        const std::string choiceKey = key == "bag" ? std::string{} : childKey;
        if (value.is_boolean()) {
            field.kind = DebugFieldKind::Toggle;
            field.value = value.get<bool>() ? "1" : "0";
        } else if (value.is_number()) {
            field.kind = DebugFieldKind::Number;
            field.value = value.dump();
        } else if (value.is_null()) {
            field.kind = DebugFieldKind::Text;
            field.value = "-";
        } else {
            field.kind = DebugFieldKind::Text;
            field.value = value.get<std::string>();
            const auto& choices = choicesFor(choiceKey, field.value);
            if (!choices.empty()) {
                field.kind = DebugFieldKind::Choice;
                const auto current = std::ranges::find(choices, field.value, &Choice::id);
                if (current != choices.end()) field.value = current->name;
            }
        }
        push(std::move(field), child, choiceKey);
    }
}

void DebugEditor::buildQuick() {
    view_.formTitle = translate_("ui.debug_quick");
    const auto row = [this](DebugFieldKind kind, std::string name, std::string value, const std::string& file,
                            const std::string& pointer, const std::string& key) {
        DebugField field;
        field.kind = kind;
        field.label = std::move(name);
        field.value = std::move(value);
        view_.fields.push_back(std::move(field));
        targets_.push_back({file, Json::json_pointer(pointer), key, {}});
    };
    const auto segment = [this, &row](const std::string& name, const std::string& file, const std::string& pointer,
                                      std::vector<std::string> ids, const std::string& prefix) {
        const std::string current = shown(load(file).at(Json::json_pointer(pointer)));
        row(DebugFieldKind::Segment, name, current, file, pointer, {});
        auto& field = view_.fields.back();
        for (std::size_t i = 0; i < ids.size(); ++i) {
            field.options.push_back(translate_(prefix + ids[i]));
            if (ids[i] == current) field.selected = static_cast<int>(i);
        }
        targets_.back().ids = std::move(ids);
    };
    std::vector<std::string> hours;
    for (const int hour : kHours) hours.push_back(std::to_string(hour));
    segment(translate_("ui.debug_time"), kSky, "/hour", hours, "ui.debug_hour_");
    row(DebugFieldKind::Number, translate_("ui.debug_exact_hour"), shown(load(kSky).at("hour")), kSky, "/hour", {});
    segment(translate_("ui.debug_weather"), kSky, "/weather", {kWeathers.begin(), kWeathers.end()},
            "ui.debug_weather_");
    segment(translate_("ui.debug_language"), kClient, "/language", {"it", "en"}, "ui.debug_f_");
    row(DebugFieldKind::Number, translate_("ui.debug_walk"), shown(load(kClient).at("stepSeconds")), kClient,
        "/stepSeconds", {});
    row(DebugFieldKind::Number, translate_("ui.debug_text_speed"), shown(load(kClient).at("messageSeconds")), kClient,
        "/messageSeconds", {});
    row(DebugFieldKind::Number, translate_("ui.debug_money"), shown(load(kStart).at("money")), kStart, "/money", {});
    row(DebugFieldKind::Button, translate_("ui.debug_restart"), {}, {}, {}, "restart");
}

void DebugEditor::buildForm() {
    view_.fields.clear();
    targets_.clear();
    if (view_.quick) {
        buildQuick();
        return;
    }
    view_.formTitle.clear();
    if (selected_.empty()) return;
    view_.formTitle = view_.item >= 0 ? view_.items[static_cast<std::size_t>(view_.item)].label : selected_;
    const Json document = load(selected_);
    walk(document, Json::json_pointer{}, {}, 0);
    if (view_.formFilter.empty()) return;
    std::vector<DebugField> fields;
    std::vector<Target> targets;
    for (std::size_t i = 0; i < view_.fields.size(); ++i) {
        const DebugField& field = view_.fields[i];
        if (field.kind == DebugFieldKind::Section ||
            !matches(field.label + " " + field.value + " " + targets_[i].pointer.to_string(), view_.formFilter))
            continue;
        fields.push_back(field);
        fields.back().depth = 0;
        targets.push_back(targets_[i]);
    }
    view_.fields = std::move(fields);
    targets_ = std::move(targets);
}

void DebugEditor::refresh() {
    view_.quick = view_.tab == 0;
    buildTabs();
    buildList();
    buildForm();
}

EditKind DebugEditor::save(const std::string& name, const Json& document) {
    const FileEntry* entry = find(name);
    if (!entry) return EditKind::None;
    backups_.push_back({entry->path, readFile(entry->path)});
    lastFile_ = name;
    writeFile(entry->path, document.dump(2) + "\n");
    loadedName_.clear();
    return entry->asset ? EditKind::Assets : EditKind::Data;
}

EditKind DebugEditor::assign(int field, Json value) {
    const Target target = targets_.at(static_cast<std::size_t>(field));
    Json document = load(target.file);
    Json& slot = document.at(target.pointer);
    if (!slot.is_null() && (slot.is_number() ? !value.is_number() : slot.type() != value.type())) return EditKind::None;
    slot = std::move(value);
    return save(target.file, document);
}

void DebugEditor::begin(Typing typing, int field, std::string initial) {
    typing_ = typing;
    view_.editing = true;
    view_.editingField = field;
    view_.prompt = translate_(typing == Typing::Value ? "ui.debug_value"
                              : typing == Typing::NewFile ? "ui.debug_new_file"
                                                          : "ui.debug_key");
    view_.buffer = std::move(initial);
}

void DebugEditor::openPicker(int field, const std::vector<Choice>& choices, bool appending) {
    picker_ = choices;
    pickerField_ = field;
    appending_ = appending;
    view_.picking = true;
    view_.pickerFilter.clear();
    view_.pickerTitle = view_.fields[static_cast<std::size_t>(field)].label;
    filterPicker();
}

void DebugEditor::filterPicker() {
    view_.options.clear();
    pickerIds_.clear();
    for (const Choice& choice : picker_) {
        if (!matches(choice.name + " " + choice.id, view_.pickerFilter)) continue;
        view_.options.push_back({choice.name, choice.name == choice.id ? std::string{} : choice.id});
        pickerIds_.push_back(choice.id);
    }
}

EditKind DebugEditor::activate(int field) {
    const Target target = targets_.at(static_cast<std::size_t>(field));
    switch (view_.fields[static_cast<std::size_t>(field)].kind) {
    case DebugFieldKind::Button:
        return EditKind::Restart;
    case DebugFieldKind::Toggle:
        return assign(field, !load(target.file).at(target.pointer).get<bool>());
    case DebugFieldKind::Choice: {
        const std::string current = load(target.file).at(target.pointer).get<std::string>();
        openPicker(field, choicesFor(target.key, current), false);
        break;
    }
    case DebugFieldKind::Number:
    case DebugFieldKind::Text:
        begin(Typing::Value, field, shown(load(target.file).at(target.pointer)));
        break;
    default:
        break;
    }
    return EditKind::None;
}

EditKind DebugEditor::step(int field, int amount) {
    const Target target = targets_.at(static_cast<std::size_t>(field));
    const Json current = load(target.file).at(target.pointer);
    if (current.is_number_integer()) return assign(field, current.get<long long>() + amount);
    const double next = current.get<double>() + amount * 0.1;
    return assign(field, static_cast<double>(static_cast<long long>(next * 1000.0 + (next > 0 ? 0.5 : -0.5))) / 1000.0);
}

EditKind DebugEditor::add(int field) {
    const Target target = targets_.at(static_cast<std::size_t>(field));
    Json document = load(target.file);
    Json& node = document.at(target.pointer);
    if (node.is_array() && !node.empty()) {
        const Json copy = node.back();
        node.push_back(copy);
        return save(target.file, document);
    }
    if (node.is_array() || target.key == "bag") {
        const auto& choices = choicesFor(target.key, {});
        if (!choices.empty()) openPicker(field, choices, true);
        else begin(Typing::NewField, field, {});
        return EditKind::None;
    }
    begin(Typing::NewField, field, {});
    return EditKind::None;
}

EditKind DebugEditor::duplicate(const std::string& name) {
    const FileEntry* source = find(selected_);
    if (!source) return EditKind::None;
    const bool asset = source->asset;
    std::filesystem::path file = std::filesystem::path(name).filename();
    if (file.extension() != ".json") file += ".json";
    const auto target = source->path.parent_path() / file;
    if (file.stem().empty() || std::filesystem::exists(target)) return EditKind::None;
    Json content = load(selected_);
    if (content.contains("id")) content["id"] = file.stem().string();
    const std::string listName = selected_.substr(0, selected_.rfind('/') + 1) + file.string();
    backups_.push_back({target, std::nullopt});
    lastFile_ = listName;
    writeFile(target, content.dump(2) + "\n");
    scan();
    selected_ = listName;
    view_.listFilter.clear();
    return asset ? EditKind::Assets : EditKind::Data;
}

EditKind DebugEditor::erase() {
    const FileEntry* entry = find(selected_);
    if (!entry) return EditKind::None;
    const bool asset = entry->asset;
    backups_.push_back({entry->path, readFile(entry->path)});
    lastFile_ = selected_;
    std::filesystem::remove(entry->path);
    scan();
    selected_.clear();
    return asset ? EditKind::Assets : EditKind::Data;
}

EditKind DebugEditor::commit() {
    view_.editing = false;
    const std::string text = view_.buffer;
    const int field = view_.editingField;
    if (typing_ == Typing::NewFile) return duplicate(text);
    const Target target = targets_.at(static_cast<std::size_t>(field));
    if (typing_ == Typing::Value) {
        const bool string = load(target.file).at(target.pointer).is_string();
        return assign(field, string ? Json(text) : parseValue(text));
    }
    if (text.empty()) return EditKind::None;
    Json document = load(target.file);
    Json& node = document.at(target.pointer);
    if (node.is_array()) {
        node.push_back(parseValue(text));
    } else {
        const auto equals = text.find('=');
        const std::string name = text.substr(0, equals);
        if (equals == std::string::npos || name.empty() || node.contains(name)) return EditKind::None;
        node[name] = parseValue(text.substr(equals + 1));
    }
    return save(target.file, document);
}

EditKind DebugEditor::handle(const DebugAction& action) {
    using Type = DebugAction::Type;
    const auto index = static_cast<std::size_t>(std::max(0, action.index));
    const bool field = action.index >= 0 && index < view_.fields.size();
    if (action.type != Type::Delete && action.type != Type::None) confirming_ = false;
    switch (action.type) {
    case Type::Tab:
        if (action.index < 0 || index >= kCategories.size()) break;
        view_.tab = action.index;
        view_.listFilter.clear();
        view_.formFilter.clear();
        view_.focus = DebugFocus::List;
        view_.editing = false;
        view_.status.clear();
        selected_.clear();
        break;
    case Type::Item:
        if (index < listed_.size()) {
            selected_ = listed_[index];
            view_.formFilter.clear();
            view_.editing = false;
        }
        break;
    case Type::Field:
        if (field) return activate(action.index);
        break;
    case Type::Minus:
    case Type::Plus:
        if (field) return step(action.index, action.type == Type::Plus ? 1 : -1);
        break;
    case Type::Segment:
        if (field && action.choice >= 0 && action.choice < static_cast<int>(targets_[index].ids.size())) {
            const std::string& id = targets_[index].ids[static_cast<std::size_t>(action.choice)];
            const bool string = load(targets_[index].file).at(targets_[index].pointer).is_string();
            return assign(action.index, string ? Json(id) : parseValue(id));
        }
        break;
    case Type::Add:
        if (field) return add(action.index);
        break;
    case Type::Remove:
        if (field) {
            const Target target = targets_[index];
            Json document = load(target.file);
            Json& parent = document.at(target.pointer.parent_pointer());
            if (parent.is_array()) parent.erase(std::stoul(target.pointer.back()));
            else parent.erase(target.pointer.back());
            return save(target.file, document);
        }
        break;
    case Type::Pick:
        if (index < pickerIds_.size()) {
            view_.picking = false;
            const std::string id = pickerIds_[index];
            if (!appending_) return assign(pickerField_, id);
            const Target target = targets_.at(static_cast<std::size_t>(pickerField_));
            Json document = load(target.file);
            Json& node = document.at(target.pointer);
            if (node.is_array()) node.push_back(id);
            else if (!node.contains(id)) node[id] = 1;
            return save(target.file, document);
        }
        break;
    case Type::ClosePicker:
        view_.picking = false;
        break;
    case Type::Duplicate:
        if (!selected_.empty())
            begin(Typing::NewFile, -1, std::filesystem::path(selected_).stem().string() + "_2");
        break;
    case Type::Delete:
        if (selected_.empty()) break;
        if (!confirming_) {
            confirming_ = true;
            view_.status = translate_("ui.debug_confirm") + " " + selected_;
            break;
        }
        confirming_ = false;
        return erase();
    case Type::FocusList:
        view_.focus = DebugFocus::List;
        break;
    case Type::FocusForm:
        view_.focus = DebugFocus::Form;
        break;
    default:
        break;
    }
    return EditKind::None;
}

EditKind DebugEditor::update(const Input& input) {
    EditKind kind = EditKind::None;
    try {
        std::string* typed = view_.editing ? &view_.buffer
                             : view_.picking ? &view_.pickerFilter
                             : view_.focus == DebugFocus::Form ? &view_.formFilter
                                                               : &view_.listFilter;
        if (!input.typed.empty()) *typed += input.typed;
        if (input.erase) eraseLast(*typed);
        if (view_.editing) {
            if (input.command == Command::Back) view_.editing = false;
            else if (input.command == Command::Confirm) kind = commit();
            else if (input.action.type != DebugAction::Type::None) {
                view_.editing = false;
                kind = handle(input.action);
            }
        } else if (view_.picking) {
            filterPicker();
            if (input.command == Command::Back) view_.picking = false;
            else if (input.command == Command::Confirm && !pickerIds_.empty())
                kind = handle({DebugAction::Type::Pick, 0, -1});
            else kind = handle(input.action);
        } else {
            try {
                refresh();
            } catch (const std::exception& error) {
                view_.status = error.what();
            }
            if (input.command == Command::Up || input.command == Command::Down) {
                const int next = view_.item + (input.command == Command::Up ? -1 : 1);
                if (next >= 0 && next < static_cast<int>(listed_.size()))
                    kind = handle({DebugAction::Type::Item, next, -1});
            } else if (input.command == Command::Back) {
                view_.listFilter.clear();
                view_.formFilter.clear();
            } else {
                kind = handle(input.action);
            }
        }
    } catch (const std::exception& error) {
        view_.status = error.what();
    }
    try {
        refresh();
    } catch (const std::exception& error) {
        view_.status = error.what();
    }
    return kind;
}

void DebugEditor::accept() { backups_.clear(); }

void DebugEditor::revert() {
    for (auto backup = backups_.rbegin(); backup != backups_.rend(); ++backup) {
        if (backup->content) writeFile(backup->path, *backup->content);
        else std::filesystem::remove(backup->path);
    }
    backups_.clear();
    scan();
    view_.editing = false;
    view_.picking = false;
    refresh();
}

}
