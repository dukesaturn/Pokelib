file(GLOB_RECURSE files RELATIVE "${DATA_DIR}" "${DATA_DIR}/*.json")
list(SORT files)

set(arrays "")
set(table "")
set(i 0)
foreach(f IN LISTS files)
    file(READ "${DATA_DIR}/${f}" hex HEX)
    string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${hex}")
    string(LENGTH "${hex}" hexlen)
    math(EXPR size "${hexlen} / 2")
    string(APPEND arrays "const unsigned char kData${i}[] = {${bytes}0x00};\n")
    string(APPEND table "    {\"${f}\", std::span<const unsigned char>(kData${i}).first(${size})},\n")
    math(EXPR i "${i} + 1")
endforeach()

file(WRITE "${OUT}"
"#include \"EmbeddedData.hpp\"

namespace pokelib::core::impl {
namespace {
${arrays}}

const EmbeddedFile kFiles[] = {
${table}};

const std::span<const EmbeddedFile> kEmbeddedFiles{kFiles};

}
")
