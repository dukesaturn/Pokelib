#include "LocaleStore.hpp"

#include <algorithm>
#include <set>

#include "JsonConvert.hpp"

namespace pokelib::editor {

namespace {

using core::JsonValue;

}

LocaleStore::LocaleStore(std::filesystem::path directory) : directory_(std::move(directory)) { reload(); }

std::vector<std::string> LocaleStore::split(const std::string& path) {
    std::vector<std::string> parts;
    std::size_t start = 0;
    while (true) {
        const std::size_t dot = path.find('.', start);
        if (dot == std::string::npos) {
            parts.push_back(path.substr(start));
            return parts;
        }
        parts.push_back(path.substr(start, dot - start));
        start = dot + 1;
    }
}

namespace {

template <typename Tree>
void fillTree(Tree& tree, const JsonValue& value) {
    if (value.isString()) {
        tree.leaf = true;
        tree.text = value.asString();
        return;
    }
    if (!value.isObject()) return;
    for (const auto& [key, child] : value.asObject()) {
        tree.kids.emplace_back(key, Tree{});
        fillTree(tree.kids.back().second, child);
    }
}

template <typename Tree>
JsonValue toJsonTree(const Tree& tree) {
    if (tree.leaf) return JsonValue::string(tree.text);
    JsonValue object = JsonValue::object();
    for (const auto& [key, child] : tree.kids) object.set(key, toJsonTree(child));
    return object;
}

}

void LocaleStore::reload() {
    languages_.clear();
    data_.clear();
    modified_ = false;
    std::vector<std::filesystem::path> files;
    if (std::filesystem::is_directory(directory_))
        for (const auto& entry : std::filesystem::directory_iterator(directory_))
            if (entry.is_regular_file() && entry.path().extension() == ".json") files.push_back(entry.path());
    std::ranges::sort(files);
    for (const auto& file : files) {
        const JsonValue json = readJsonFile(file);
        Language language;
        language.id = file.stem().string();
        for (const auto& [key, value] : json.asObject()) {
            if (key == "name" && value.isString()) language.name = value.asString();
            if (key == "texts") fillTree(language.texts, value);
        }
        languages_.push_back(language.id);
        data_.push_back(std::move(language));
    }
}

std::string LocaleStore::languageName(const std::string& language) const {
    for (const auto& l : data_)
        if (l.id == language) return l.name.empty() ? language : l.name;
    return language;
}

std::optional<std::string> LocaleStore::read(const Tree& tree, const std::vector<std::string>& segments, std::size_t index) {
    if (index == segments.size()) return tree.leaf ? std::optional<std::string>(tree.text) : std::nullopt;
    for (const auto& [key, child] : tree.kids)
        if (key == segments[index]) return read(child, segments, index + 1);
    return std::nullopt;
}

void LocaleStore::write(Tree& tree, const std::vector<std::string>& segments, std::size_t index, const std::string& text) {
    if (index == segments.size()) {
        tree.leaf = true;
        tree.text = text;
        tree.kids.clear();
        return;
    }
    tree.leaf = false;
    for (auto& [key, child] : tree.kids)
        if (key == segments[index]) {
            write(child, segments, index + 1, text);
            return;
        }
    tree.kids.emplace_back(segments[index], Tree{});
    write(tree.kids.back().second, segments, index + 1, text);
}

void LocaleStore::remove(Tree& tree, const std::vector<std::string>& segments, std::size_t index) {
    if (index >= segments.size()) return;
    for (auto it = tree.kids.begin(); it != tree.kids.end(); ++it) {
        if (it->first != segments[index]) continue;
        if (index + 1 == segments.size()) tree.kids.erase(it);
        else {
            remove(it->second, segments, index + 1);
            if (!it->second.leaf && it->second.kids.empty()) tree.kids.erase(it);
        }
        return;
    }
}

void LocaleStore::collect(const Tree& tree, const std::string& prefix, std::vector<std::string>& out) {
    if (tree.leaf) {
        out.push_back(prefix);
        return;
    }
    for (const auto& [key, child] : tree.kids) collect(child, prefix.empty() ? key : prefix + "." + key, out);
}

std::optional<std::string> LocaleStore::text(const std::string& language, const std::string& path) const {
    for (const auto& l : data_)
        if (l.id == language) return read(l.texts, split(path), 0);
    return std::nullopt;
}

void LocaleStore::setText(const std::string& language, const std::string& path, const std::string& text) {
    for (auto& l : data_)
        if (l.id == language) {
            if (read(l.texts, split(path), 0) == text) return;
            write(l.texts, split(path), 0, text);
            modified_ = true;
        }
}

void LocaleStore::erase(const std::string& path) {
    for (auto& l : data_)
        if (read(l.texts, split(path), 0)) {
            remove(l.texts, split(path), 0);
            modified_ = true;
        }
}

std::vector<std::string> LocaleStore::paths() const {
    std::vector<std::string> result;
    std::set<std::string> seen;
    for (const auto& l : data_) {
        std::vector<std::string> own;
        collect(l.texts, {}, own);
        for (auto& path : own)
            if (seen.insert(path).second) result.push_back(std::move(path));
    }
    return result;
}

std::vector<std::string> LocaleStore::childKeys(const std::string& prefix) const {
    std::vector<std::string> keys;
    const std::string start = prefix + ".";
    for (const auto& path : paths()) {
        if (!path.starts_with(start)) continue;
        const std::string rest = path.substr(start.size());
        const std::string key = rest.substr(0, rest.find('.'));
        if (std::ranges::find(keys, key) == keys.end()) keys.push_back(key);
    }
    return keys;
}

void LocaleStore::save() {
    for (const auto& l : data_) {
        JsonValue file = JsonValue::object();
        file.set("name", JsonValue::string(l.name));
        file.set("texts", toJsonTree(l.texts));
        writeJsonFile(directory_ / (l.id + ".json"), file);
    }
    modified_ = false;
}

}
