#pragma once

#include <string>
#include <vector>

namespace pokelib {

struct FriendshipTier {
    int below = 0;
    int gain = 0;
};

struct GameConfig {
    int maxPartySize = 6;
    int maxMoves = 4;
    int maxItemStack = 99;
    int pcBoxCount = 8;
    int pcBoxSize = 30;
    int maxIv = 31;
    int maxEvPerStat = 252;
    int maxEvTotal = 510;
    int natureIncreasePercent = 110;
    int natureDecreasePercent = 90;
    int baseFriendship = 70;
    int maxLevel = 100;
    int shinyOdds = 0;
    int defaultHatchSteps = 1280;
    int eggCheckSteps = 256;
    int eggSameSpeciesPercent = 70;
    int eggDifferentSpeciesPercent = 50;
    int eggInheritedIvs = 3;
    std::vector<FriendshipTier> friendshipOnLevelUp{{100, 5}, {200, 4}};
    int friendshipOnLevelUpOtherwise = 3;
    int friendshipOnFaint = -1;
    int friendshipOnHatch = 120;
    int hallOfFameMoney = 20000;
    std::string hallOfFameBadge = "champion";
    int dayCareCapacity = 2;
    int baseObedienceLevel = 10;
    int statBaseMultiplier = 2;
    int statEvDivisor = 4;
    int statLevelDivisor = 100;
    int hpLevelBonus = 10;
    int statFlatBonus = 5;
};

}
