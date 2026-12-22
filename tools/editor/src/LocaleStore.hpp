#pragma once

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

namespace pokelib::editor {

class LocaleStore {
public:
    explicit LocaleStore(std::filesystem::path directory);

    const std::vector<std::string>& languages() const noexcept { return languages_; }
    std::string languageName(const std::string& language) const;

    std::optional<std::string> text(const std::string& language, const std::string& path) const;
    void setText(const std::string& language, const std::string& path, const std::string& text);
    void erase(const std::string& path);

    std::vector<std::string> paths() const;
    std::vector<std::string> childKeys(const std::string& prefix) const;

    bool modified() const noexcept { return modified_; }
    void save();
    void reload();

private:
    struct Tree {
        bool leaf = false;
        std::string text;
        std::vector<std::pair<std::string, Tree>> kids;
    };

    struct Language {
        std::string id;
        std::string name;
        Tree texts;
    };

    static std::vector<std::string> split(const std::string& path);
    static std::optional<std::string> read(const Tree& tree, const std::vector<std::string>& segments, std::size_t index);
    static void write(Tree& tree, const std::vector<std::string>& segments, std::size_t index, const std::string& text);
    static void remove(Tree& tree, const std::vector<std::string>& segments, std::size_t index);
    static void collect(const Tree& tree, const std::string& prefix, std::vector<std::string>& out);

    std::filesystem::path directory_;
    std::vector<std::string> languages_;
    std::vector<Language> data_;
    bool modified_ = false;
};

}
