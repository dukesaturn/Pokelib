include(Catch)

add_executable(pokelib_core_tests
    core/test_json_service.cpp
    core/test_resource_provider.cpp
    core/test_primitives.cpp
)
target_link_libraries(pokelib_core_tests PRIVATE pokelib::core Catch2::Catch2WithMain)
catch_discover_tests(pokelib_core_tests)

file(GLOB_RECURSE POKELIB_TEST_DATA_FILES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/data/*.json")
set(POKELIB_TEST_EMBEDDED_CPP "${CMAKE_CURRENT_BINARY_DIR}/generated/TestEmbeddedData.cpp")
add_custom_command(
    OUTPUT "${POKELIB_TEST_EMBEDDED_CPP}"
    COMMAND ${CMAKE_COMMAND}
            -DDATA_DIR=${CMAKE_CURRENT_SOURCE_DIR}/data
            -DOUT=${POKELIB_TEST_EMBEDDED_CPP}
            -P ${PROJECT_SOURCE_DIR}/cmake/embed_data.cmake
    DEPENDS ${POKELIB_TEST_DATA_FILES} ${PROJECT_SOURCE_DIR}/cmake/embed_data.cmake
    COMMENT "Embedding the test world"
    VERBATIM)

add_executable(pokelib_tests
    ${POKELIB_TEST_EMBEDDED_CPP}
    test_version.cpp
    test_data_repository.cpp
    test_random.cpp
    test_localization.cpp
    test_pokemon.cpp
    test_bag.cpp
    test_item_service.cpp
    test_trainer.cpp
    test_save_service.cpp
    test_world.cpp
    test_time_of_day.cpp
    test_encounters.cpp
    test_places.cpp
    test_events.cpp
    test_standard_rules.cpp
    test_status_effects.cpp
    test_exploration.cpp
    test_battle_session.cpp
    test_league.cpp
    test_battle.cpp
    test_game_context.cpp
    test_game_state.cpp
    test_descriptive_events.cpp
    test_interactions.cpp
    test_encounter_modifiers.cpp
    test_quests.cpp
    test_battle_mechanics.cpp
    test_evolution_triggers.cpp
    test_collection.cpp
    test_breeding.cpp
    test_save_slots.cpp
)
target_include_directories(pokelib_tests PRIVATE ${PROJECT_SOURCE_DIR}/src/impl ${PROJECT_SOURCE_DIR}/core/src)
target_link_libraries(pokelib_tests PRIVATE pokelib::pokelib pokelib::core Catch2::Catch2WithMain)
catch_discover_tests(pokelib_tests)

add_executable(pokelib_base_tests test_base_data.cpp)
target_link_libraries(pokelib_base_tests PRIVATE pokelib::pokelib Catch2::Catch2WithMain)
catch_discover_tests(pokelib_base_tests)
