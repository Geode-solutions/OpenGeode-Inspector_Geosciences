# Copyright (c) 2019 - 2026 Geode-solutions
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.

add_geode_library(
    NAME inspection
    FOLDER "geode/inspector_geosciences/inspection"
    SOURCES
        "geology/geology_helpers.cpp"
        "geology/cross_section_geology.cpp"
        "geology/structural_model_geology.cpp"
        "geology/well_geology.cpp"
        "common.cpp"
        "cross_section_inspection.cpp"
        "structural_model_inspection.cpp"
        "well_inspection.cpp"
    PUBLIC_HEADERS
        "geology/cross_section_geology.hpp"
        "geology/structural_model_geology.hpp"
        "geology/well_geology.hpp"
        "common.hpp"
        "cross_section_inspection.hpp"
        "structural_model_inspection.hpp"
        "well_inspection.hpp"
    INTERNAL_HEADERS
        "geology/geology_helpers.hpp"
    PUBLIC_DEPENDENCIES
        OpenGeode::basic
        OpenGeode-Inspector::inspection
    PRIVATE_DEPENDENCIES
        OpenGeode::mesh
        OpenGeode::model
        OpenGeode-Geosciences::explicit
        OpenGeode-Geosciences::implicit
)

