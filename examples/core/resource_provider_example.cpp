#include <iostream>

#include "pokelib/core/CoreServices.hpp"

int main(int argc, char** argv) {
    using namespace pokelib::core;

    auto embedded = createEmbeddedResourceProvider();
    std::cout << "Embedded files in config/:\n";
    for (const auto& path : embedded->list("config")) std::cout << "  " << path << '\n';

    std::vector<std::unique_ptr<IResourceProvider>> layers;
    if (argc > 1) layers.push_back(createDirectoryResourceProvider(argv[1]));
    layers.push_back(std::move(embedded));
    auto resources = createLayeredResourceProvider(std::move(layers));

    if (auto text = resources->read("config/game.json"))
        std::cout << "\nconfig/game.json (" << text->size() << " bytes):\n" << *text << '\n';
    else
        std::cout << "config/game.json not found\n";
    return 0;
}
