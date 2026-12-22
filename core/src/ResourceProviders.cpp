#include <algorithm>
#include <fstream>
#include <iterator>

#include "EmbeddedData.hpp"
#include "pokelib/core/CoreServices.hpp"

namespace pokelib::core {
namespace impl {
namespace {

std::string dirPrefix(std::string_view dir) {
    while (!dir.empty() && dir.front() == '/') dir.remove_prefix(1);
    std::string p(dir);
    if (!p.empty() && p.back() != '/') p.push_back('/');
    return p;
}

class EmbeddedResourceProvider final : public IResourceProvider {
public:
    std::optional<std::string> read(std::string_view path) const override {
        for (const EmbeddedFile& f : kEmbeddedFiles)
            if (path == f.path) return std::string(f.data.begin(), f.data.end());
        return std::nullopt;
    }

    std::vector<std::string> list(std::string_view directory) const override {
        const std::string prefix = dirPrefix(directory);
        std::vector<std::string> out;
        for (const EmbeddedFile& f : kEmbeddedFiles) {
            std::string p(f.path);
            if (p.starts_with(prefix)) out.push_back(std::move(p));
        }
        std::sort(out.begin(), out.end());
        return out;
    }
};

class DirectoryResourceProvider final : public IResourceProvider {
public:
    explicit DirectoryResourceProvider(std::filesystem::path root) : root_(std::move(root)) {}

    std::optional<std::string> read(std::string_view path) const override {
        auto full = resolve(path);
        if (!full) return std::nullopt;
        std::error_code ec;
        if (!std::filesystem::is_regular_file(*full, ec)) return std::nullopt;
        std::ifstream in(*full, std::ios::binary);
        if (!in) return std::nullopt;
        return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }

    std::vector<std::string> list(std::string_view directory) const override {
        std::vector<std::string> out;
        auto dir = resolve(directory.empty() ? std::string_view(".") : directory);
        std::error_code ec;
        if (!dir || !std::filesystem::is_directory(*dir, ec)) return out;
        for (auto it = std::filesystem::recursive_directory_iterator(*dir, ec);
             !ec && it != std::filesystem::recursive_directory_iterator(); it.increment(ec)) {
            if (!it->is_regular_file(ec)) continue;
            out.push_back(it->path().lexically_relative(root_).generic_string());
        }
        std::sort(out.begin(), out.end());
        return out;
    }

private:

    std::optional<std::filesystem::path> resolve(std::string_view path) const {
        std::filesystem::path rel(path);
        if (rel.is_absolute()) return std::nullopt;
        for (const auto& part : rel)
            if (part == "..") return std::nullopt;
        return root_ / rel;
    }

    std::filesystem::path root_;
};

class LayeredResourceProvider final : public IResourceProvider {
public:
    explicit LayeredResourceProvider(std::vector<std::unique_ptr<IResourceProvider>> layers)
        : layers_(std::move(layers)) {}

    std::optional<std::string> read(std::string_view path) const override {
        for (const auto& l : layers_)
            if (auto content = l->read(path)) return content;
        return std::nullopt;
    }

    std::vector<std::string> list(std::string_view directory) const override {
        std::vector<std::string> out;
        for (const auto& l : layers_) {
            auto part = l->list(directory);
            out.insert(out.end(), std::make_move_iterator(part.begin()),
                       std::make_move_iterator(part.end()));
        }
        std::sort(out.begin(), out.end());
        out.erase(std::unique(out.begin(), out.end()), out.end());
        return out;
    }

private:
    std::vector<std::unique_ptr<IResourceProvider>> layers_;
};

}
}

std::unique_ptr<IResourceProvider> createEmbeddedResourceProvider() {
    return std::make_unique<impl::EmbeddedResourceProvider>();
}

std::unique_ptr<IResourceProvider> createDirectoryResourceProvider(std::filesystem::path root) {
    return std::make_unique<impl::DirectoryResourceProvider>(std::move(root));
}

std::unique_ptr<IResourceProvider> createLayeredResourceProvider(
    std::vector<std::unique_ptr<IResourceProvider>> layers) {
    return std::make_unique<impl::LayeredResourceProvider>(std::move(layers));
}

}
