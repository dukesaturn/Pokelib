#include "EditorContext.hpp"

#include <algorithm>

namespace pokelib::editor {

EditorContext::EditorContext(std::filesystem::path root)
    : project(root), locales(root / "locales") {
    refresh();
}

void EditorContext::refresh() {
    lookups = project.lookups();
    for (const auto& cls : locales.childKeys("trainer_class"))
        if (std::ranges::find(lookups["trainerClasses"], cls) == lookups["trainerClasses"].end())
            lookups["trainerClasses"].push_back(cls);
    emit refreshed();
}

}
