#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "../../include/stats.hpp"

namespace py = pybind11;


void bind_stats(py::module &m) {
    
    py::class_<CacheLevelStats>(m, "CacheLevelStats")
        .def_readonly("totalAccesses", &CacheLevelStats::totalAccesses)
        .def_readonly("totalHits", &CacheLevelStats::totalHits)
        .def_readonly("totalMisses", &CacheLevelStats::totalMisses)
        .def_readonly("totalReads", &CacheLevelStats::totalReads)
        .def_readonly("readHits", &CacheLevelStats::ReadHits)
        .def_readonly("readMisses", &CacheLevelStats::ReadMisses)
        .def_readonly("totalWrites", &CacheLevelStats::totalWrites)
        .def_readonly("writeHits", &CacheLevelStats::WriteHits)
        .def_readonly("writeMisses", &CacheLevelStats::WriteMisses)
        .def_readonly("totalEvictions", &CacheLevelStats::totalEvictions)
        .def_readonly("cleanEvictions", &CacheLevelStats::cleanEvictions)
        .def_readonly("dirtyEvictions", &CacheLevelStats::dirtyEvictions);

    py::class_<GlobalCacheStats>(m, "GlobalCacheStats")
        .def_readonly("L1D", &GlobalCacheStats::L1D)
        .def_readonly("L1I", &GlobalCacheStats::L1I)
        .def_readonly("L2", &GlobalCacheStats::L2)
        .def_readonly("L3", &GlobalCacheStats::L3)
        .def_readonly("totalAccesses", &GlobalCacheStats::totalAccesses)
        .def_readonly("totalHits", &GlobalCacheStats::totalHits)
        .def_readonly("totalMisses", &GlobalCacheStats::totalMisses)
        .def_readonly("ramAccessesRead", &GlobalCacheStats::ramAccessesRead)
        .def_readonly("ramAccessesWrite", &GlobalCacheStats::ramAccessesWrite);

    py::class_<Stats>(m, "Stats")
        .def_static("getInstance", &Stats::getInstance, py::return_value_policy::reference)
        .def("getGlobalCacheStats", &Stats::getGlobalCacheStats, py::return_value_policy::reference_internal);
}
