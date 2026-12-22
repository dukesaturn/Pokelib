#pragma once

#include <filesystem>
#include <memory>
#include <vector>

#include "pokelib/core/IJsonService.hpp"
#include "pokelib/core/IResourceProvider.hpp"

namespace pokelib::core {

std::unique_ptr<IJsonService> createJsonService();

std::unique_ptr<IResourceProvider> createEmbeddedResourceProvider();

std::unique_ptr<IResourceProvider> createDirectoryResourceProvider(std::filesystem::path root);

std::unique_ptr<IResourceProvider> createLayeredResourceProvider(
    std::vector<std::unique_ptr<IResourceProvider>> layers);

}
