#include "Bindings.hpp"

PYBIND11_MODULE(_native, m) {
    using namespace pokepy;

    py::register_exception<DataError>(m, "DataError", PyExc_RuntimeError);
    py::register_exception<SaveError>(m, "SaveError", PyExc_RuntimeError);
    py::register_exception<WorldError>(m, "WorldError", PyExc_RuntimeError);

    m.attr("__version__") = std::string(version());
    m.attr("SAVE_FORMAT_VERSION") = kSaveFormatVersion;

    bindStatus(m);
    bindData(m);
    bindModel(m);
    bindBattle(m);
    bindServices(m);
}
