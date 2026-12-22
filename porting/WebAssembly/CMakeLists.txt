cmake_minimum_required(VERSION 3.25)
project(pokelib_webassembly LANGUAGES CXX)

if(NOT EMSCRIPTEN)
    message(FATAL_ERROR "Configure this project with the Emscripten toolchain (see docs/md/en/porting/webassembly.md)")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-fexceptions)

set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
set(POKELIB_INSTALL OFF)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../.. pokelib EXCLUDE_FROM_ALL)

add_executable(pokelib_wasm
    src/Convert.cpp
    src/ModelBindings.cpp
    src/BattleBindings.cpp
    src/ServiceBindings.cpp
)
target_link_libraries(pokelib_wasm PRIVATE pokelib::pokelib)
target_compile_options(pokelib_wasm PRIVATE -Wall -Wextra)
target_link_options(pokelib_wasm PRIVATE
    --bind
    -fexceptions
    -sMODULARIZE=1
    -sEXPORT_ES6=1
    -sEXPORT_NAME=createPokelibModule
    -sENVIRONMENT=web,worker,node
    -sALLOW_MEMORY_GROWTH=1
    -sSTACK_SIZE=1048576
    -sASYNCIFY=1
    -sASYNCIFY_STACK_SIZE=131072
    -sEXPORT_EXCEPTION_HANDLING_HELPERS=1
    -sFORCE_FILESYSTEM=1
    -sEXPORTED_RUNTIME_METHODS=FS
    -lidbfs.js
)

set(PACKAGE_DIR ${CMAKE_CURRENT_BINARY_DIR}/dist)
set_target_properties(pokelib_wasm PROPERTIES
    OUTPUT_NAME pokelib-core
    SUFFIX .mjs
    RUNTIME_OUTPUT_DIRECTORY ${PACKAGE_DIR})
add_custom_target(pokelib_wasm_package ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/js ${PACKAGE_DIR}
    VERBATIM)
add_dependencies(pokelib_wasm_package pokelib_wasm)

enable_testing()
find_program(NODE_EXECUTABLE NAMES node REQUIRED NO_CMAKE_FIND_ROOT_PATH)
add_test(NAME wasm COMMAND ${NODE_EXECUTABLE} --test ${CMAKE_CURRENT_SOURCE_DIR}/tests/bindings.test.mjs)
set_tests_properties(wasm PROPERTIES ENVIRONMENT "POKELIB_DIST=${PACKAGE_DIR}")
