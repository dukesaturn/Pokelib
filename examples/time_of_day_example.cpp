#include <iostream>

#include "ExampleWorld.hpp"
#include "pokelib/Services.hpp"

int main() {
    using namespace pokelib;

    auto game = createGameContext(withExampleWorld());
    ITimeOfDayService& time = game->timeOfDay();
    ILocalizationService& text = game->localization();

    std::cout << "periods:\n";
    for (const auto& period : time.periods())
        std::cout << "  " << text.text("time_of_day." + period.id) << ": from " << period.from << " to " << period.to << '\n';

    for (int hour : {3, 7, 12, 19, 23}) {
        std::cout << "\nat " << hour << ":00 it is " << text.text("time_of_day." + time.periodAt(hour).id)
                  << ", on Route 1 (grass) you can meet:\n";
        for (const auto& species : game->data().allSpecies())
            for (const auto& encounter : species.encounters)
                if (encounter.mapId == "route_1" && encounter.kind == "grass" && time.matches(encounter.periods, hour))
                    std::cout << "  " << text.text("species." + species.id) << " L" << encounter.minLevel << "-"
                              << encounter.maxLevel << " (weight " << encounter.weight << ")\n";
    }
    return 0;
}
