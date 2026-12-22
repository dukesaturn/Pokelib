file(GLOB_RECURSE POKELIB_DATA_FILES CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/data/*.json")
set(POKELIB_EMBEDDED_CPP "${CMAKE_CURRENT_BINARY_DIR}/generated/EmbeddedData.cpp")
add_custom_command(
    OUTPUT "${POKELIB_EMBEDDED_CPP}"
    COMMAND ${CMAKE_COMMAND}
            -DDATA_DIR=${PROJECT_SOURCE_DIR}/data
            -DOUT=${POKELIB_EMBEDDED_CPP}
            -P ${PROJECT_SOURCE_DIR}/cmake/embed_data.cmake
    DEPENDS ${POKELIB_DATA_FILES} ${PROJECT_SOURCE_DIR}/cmake/embed_data.cmake
    COMMENT "Embedding JSON data"
    VERBATIM)

add_library(pokelib_core STATIC
    src/NlohmannJsonService.cpp
    src/ResourceProviders.cpp
    ${POKELIB_EMBEDDED_CPP}
)
add_library(pokelib::core ALIAS pokelib_core)
set_target_properties(pokelib_core PROPERTIES EXPORT_NAME core)

target_include_directories(pokelib_core PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
target_include_directories(pokelib_core PRIVATE src)
target_link_libraries(pokelib_core PRIVATE nlohmann_json::nlohmann_json)
target_compile_options(pokelib_core PRIVATE ${POKELIB_WARNINGS})
