cmake_minimum_required(VERSION 3.25)
project(pokelib VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(POKELIB_BUILD_TESTS "Build tests" ON)
option(POKELIB_BUILD_EXAMPLES "Build examples" ON)
option(POKELIB_BUILD_TOOLS "Build the data editor and its tests" ON)

if(MSVC)
    set(POKELIB_WARNINGS /W4)
    add_compile_options(/utf-8)
else()
    set(POKELIB_WARNINGS -Wall -Wextra -Wpedantic)
endif()

find_package(nlohmann_json REQUIRED)

add_subdirectory(core)

add_library(pokelib STATIC
    src/version.cpp
    src/model/Stats.cpp
    src/model/Gender.cpp
    src/model/Status.cpp
    src/model/Pokemon.cpp
    src/model/ItemData.cpp
    src/model/Bag.cpp
    src/model/Pokedex.cpp
    src/model/PcStorage.cpp
    src/model/Trainer.cpp
    src/model/GameState.cpp
    src/model/WorldData.cpp
    src/model/BattleEvent.cpp
    src/model/Battle.cpp
    src/model/TypeChart.cpp
    src/model/GrowthRate.cpp
    src/impl/DataRepository.cpp
    src/impl/Random.cpp
    src/impl/LocalizationService.cpp
    src/impl/PokemonFactory.cpp
    src/impl/ItemService.cpp
    src/impl/TrainerFactory.cpp
    src/impl/WorldService.cpp
    src/impl/TimeOfDayService.cpp
    src/impl/EncounterService.cpp
    src/impl/StoryService.cpp
    src/impl/EventService.cpp
    src/impl/InteractionService.cpp
    src/events/HealPartyEvent.cpp
    src/events/NewGameEvent.cpp
    src/events/DefeatEvent.cpp
    src/events/VictoryEvent.cpp
    src/events/HallOfFameEvent.cpp
    src/events/WildVictoryEvent.cpp
    src/events/CaughtEvent.cpp
    src/events/FledEvent.cpp
    src/events/LevelUpEvent.cpp
    src/events/StepTakenEvent.cpp
    src/events/PokemonFaintedEvent.cpp
    src/events/EvolutionEvent.cpp
    src/events/MapEnterEvent.cpp
    src/events/MapExitEvent.cpp
    src/events/BuildingEnterEvent.cpp
    src/events/BuildingExitEvent.cpp
    src/events/TalkEvent.cpp
    src/events/ItemFoundEvent.cpp
    src/events/ShinyFoundEvent.cpp
    src/events/ShopBoughtEvent.cpp
    src/events/ShopSoldEvent.cpp
    src/events/QuestStartedEvent.cpp
    src/events/QuestCompletedEvent.cpp
    src/events/TradeCompletedEvent.cpp
    src/events/TimeOfDayChangedEvent.cpp
    src/events/MoveLearnRequestedEvent.cpp
    src/events/GameLoadedEvent.cpp
    src/events/GameSavedEvent.cpp
    src/events/StoryFlagSetEvent.cpp
    src/events/FieldMoveUsedEvent.cpp
    src/events/FlyToEvent.cpp
    src/events/PcDepositEvent.cpp
    src/events/PcWithdrawEvent.cpp
    src/events/PcOpenedEvent.cpp
    src/events/PokemonReceivedEvent.cpp
    src/events/StarterChosenEvent.cpp
    src/events/ItemUsedEvent.cpp
    src/events/EggHatchedEvent.cpp
    src/events/CenterHealedEvent.cpp
    src/events/BadgeEarnedEvent.cpp
    src/events/TrainerChallengedEvent.cpp
    src/events/LevelCapReachedEvent.cpp
    src/events/FriendshipChangedEvent.cpp
    src/events/GameWonEvent.cpp
    src/events/StandardEvents.cpp
    src/impl/FriendshipService.cpp
    src/impl/EvolutionService.cpp
    src/impl/PokedexService.cpp
    src/impl/StatusRegistry.cpp
    src/status/BadPoisonStatusEffect.cpp
    src/status/BurnStatusEffect.cpp
    src/status/FreezeStatusEffect.cpp
    src/status/ParalysisStatusEffect.cpp
    src/status/PoisonStatusEffect.cpp
    src/status/SleepStatusEffect.cpp
    src/status/StandardStatuses.cpp
    src/events/StatusAppliedEvent.cpp
    src/events/StatusCuredEvent.cpp
    src/impl/ObedienceService.cpp
    src/impl/GiftService.cpp
    src/impl/WildOutcome.cpp
    src/impl/QuestService.cpp
    src/impl/ExplorationService.cpp
    src/impl/DescriptiveEventService.cpp
    src/impl/ShopService.cpp
    src/impl/CenterService.cpp
    src/impl/ClockService.cpp
    src/impl/DefeatService.cpp
    src/impl/PokemonTradeService.cpp
    src/impl/BreedingService.cpp
    src/impl/SaveSlotService.cpp
    src/impl/TrainerEncounterService.cpp
    src/impl/SaveService.cpp
    src/impl/battle/Damage.cpp
    src/impl/battle/MoveEffects.cpp
    src/impl/battle/BattleAi.cpp
    src/impl/battle/BattleEngine.cpp
    src/impl/battle/BattleRunner.cpp
    src/impl/battle/BattleSession.cpp
    src/impl/GameContext.cpp
)
add_library(pokelib::pokelib ALIAS pokelib)

target_include_directories(pokelib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_include_directories(pokelib PRIVATE src/impl)
target_link_libraries(pokelib PRIVATE pokelib::core)
target_compile_options(pokelib PRIVATE ${POKELIB_WARNINGS})
target_compile_definitions(pokelib PRIVATE POKELIB_VERSION="${PROJECT_VERSION}")
set_target_properties(pokelib PROPERTIES VERSION ${PROJECT_VERSION} EXPORT_NAME pokelib)
target_include_directories(pokelib PUBLIC $<INSTALL_INTERFACE:include>)

option(POKELIB_INSTALL "Generate the install rules" ON)
if(POKELIB_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)
    install(TARGETS pokelib pokelib_core EXPORT pokelibTargets
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
            INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
    install(DIRECTORY include/pokelib DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
    install(EXPORT pokelibTargets NAMESPACE pokelib:: DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pokelib)
    configure_package_config_file(cmake/pokelibConfig.cmake.in "${CMAKE_CURRENT_BINARY_DIR}/pokelibConfig.cmake"
                                  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pokelib)
    write_basic_package_version_file("${CMAKE_CURRENT_BINARY_DIR}/pokelibConfigVersion.cmake"
                                     VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/pokelibConfig.cmake"
                  "${CMAKE_CURRENT_BINARY_DIR}/pokelibConfigVersion.cmake"
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/pokelib)
endif()

if(POKELIB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(POKELIB_BUILD_TESTS)
    find_package(Catch2 REQUIRED)
    enable_testing()
    add_subdirectory(tests)
endif()

if(POKELIB_BUILD_TOOLS)
    add_subdirectory(tools)
endif()
