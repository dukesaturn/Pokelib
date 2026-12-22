#include "engine/Theme.hpp"

#include <array>
#include <numeric>
#include <stdexcept>

namespace game::engine {

Typeface::Typeface(const std::filesystem::path& file) {
    if (!std::filesystem::exists(file)) throw std::runtime_error("missing font " + file.string());
    std::array<int, 224> codepoints{};
    std::iota(codepoints.begin(), codepoints.end(), 32);
    font_ = LoadFontEx(file.string().c_str(), 64, codepoints.data(), static_cast<int>(codepoints.size()));
    GenTextureMipmaps(&font_.texture);
    SetTextureFilter(font_.texture, TEXTURE_FILTER_TRILINEAR);
}

Typeface::~Typeface() { UnloadFont(font_); }

void Typeface::write(const std::string& text, float x, float y, float size, Color color) const {
    if (color.r + color.g + color.b > 600)
        DrawTextEx(font_, text.c_str(), {x + 1.5F, y + 2.0F}, size, 0.5F, Fade(BLACK, 0.45F * color.a / 255.0F));
    DrawTextEx(font_, text.c_str(), {x, y}, size, 0.5F, color);
}

float Typeface::width(const std::string& text, float size) const {
    return MeasureTextEx(font_, text.c_str(), size, 0.5F).x;
}

}
