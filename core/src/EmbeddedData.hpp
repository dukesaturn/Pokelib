#pragma once

#include <span>
#include <string_view>

namespace pokelib::core::impl {

struct EmbeddedFile {
    std::string_view path;
    std::span<const unsigned char> data;
};

extern const std::span<const EmbeddedFile> kEmbeddedFiles;

}
