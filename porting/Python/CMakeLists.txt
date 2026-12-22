cmake_minimum_required(VERSION 3.25)
project(pokelib_python LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(POKELIB_BUILD_TESTS OFF)
set(POKELIB_BUILD_EXAMPLES OFF)
set(POKELIB_BUILD_TOOLS OFF)
set(POKELIB_INSTALL OFF)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../.. pokelib EXCLUDE_FROM_ALL)

set(PYBIND11_FINDPYTHON ON)
find_package(pybind11 REQUIRED)

pybind11_add_module(_native
    src/Module.cpp
    src/DataBindings.cpp
    src/ModelBindings.cpp
    src/BattleBindings.cpp
    src/ServiceBindings.cpp
    src/FlowBindings.cpp
)
target_link_libraries(_native PRIVATE pokelib::pokelib)
if(MSVC)
    target_compile_options(_native PRIVATE /W4 /utf-8)
else()
    target_compile_options(_native PRIVATE -Wall -Wextra)
endif()

set(PACKAGE_DIR ${CMAKE_CURRENT_BINARY_DIR}/python/pokelib)
set_target_properties(_native PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${PACKAGE_DIR})
add_custom_target(pokelib_python_package ALL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/pokelib/__init__.py ${PACKAGE_DIR}/__init__.py
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/pokelib/_native.pyi ${PACKAGE_DIR}/_native.pyi
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/pokelib/py.typed ${PACKAGE_DIR}/py.typed
    VERBATIM)
add_dependencies(pokelib_python_package _native)

enable_testing()
add_test(NAME python COMMAND ${Python_EXECUTABLE} -m unittest discover -s ${CMAKE_CURRENT_SOURCE_DIR}/tests -v)
set_tests_properties(python PROPERTIES ENVIRONMENT "PYTHONPATH=${CMAKE_CURRENT_BINARY_DIR}/python")
