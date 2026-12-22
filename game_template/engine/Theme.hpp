#pragma once

#include <filesystem>
#include <string>

#include <raylib.h>

namespace game::engine {

class Typeface {
public:
    explicit Typeface(const std::filesystem::path& file);
    Typeface(const Typeface&) = delete;
    Typeface& operator=(const Typeface&) = delete;
    ~Typeface();

    void write(const std::string& text, float x, float y, float size, Color color) const;
    float width(const std::string& text, float size) const;

private:
    Font font_{};
};

}
