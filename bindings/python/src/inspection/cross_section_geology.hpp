/*
 * Copyright (c) 2019 - 2026 Geode-solutions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#include "../docstrings.hpp"
#include <geode/bindings/python/doc.hpp>

#include <geode/geosciences/explicit/representation/core/cross_section.hpp>

#include <geode/inspector_geosciences/inspection/geology/cross_section_geology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_cross_section_geology_inspector( pybind11::module& module )
    {
        auto result =
            define_inspection_result< CrossSectionGeologyInspectionResult >(
                module, "CrossSectionGeologyInspectionResult",
                DOC( CrossSectionGeologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, CrossSectionGeologyInspectionResult,
            components_not_part_of_geology,
            DOC( CrossSectionGeologyInspectionResult,
                components_not_part_of_geology ) );
        INSPECTION_RESULT_MEMBER( result, CrossSectionGeologyInspectionResult,
            empty_geological_components,
            DOC( CrossSectionGeologyInspectionResult,
                empty_geological_components ) );
        INSPECTION_RESULT_MEMBER( result, CrossSectionGeologyInspectionResult,
            invalid_horizons,
            DOC( CrossSectionGeologyInspectionResult, invalid_horizons ) );

        pybind11::class_< CrossSectionGeologyInspector >( module,
            "CrossSectionGeologyInspector",
            DOC( CrossSectionGeologyInspector ) )
            .def( pybind11::init< const CrossSection& >(),
                pybind11::arg( "cross_section" ),
                pybind11::keep_alive< 1, 2 >(), ReleaseGil(),
                DOC( CrossSectionGeologyInspector,
                    CrossSectionGeologyInspector ) ". The inspector keeps the "
                                                   "CrossSection alive" )
            .def( "cross_section_geology_is_valid",
                &CrossSectionGeologyInspector::cross_section_geology_is_valid,
                ReleaseGil(),
                DOC( CrossSectionGeologyInspector,
                    cross_section_geology_is_valid ) )
            .def( "geometrical_components_are_linked_to_geology",
                &CrossSectionGeologyInspector::
                    geometrical_components_are_linked_to_geology,
                ReleaseGil(),
                DOC( CrossSectionGeologyInspector,
                    geometrical_components_are_linked_to_geology ) )
            .def( "geological_components_are_linked_to_geometry",
                &CrossSectionGeologyInspector::
                    geological_components_are_linked_to_geometry,
                ReleaseGil(),
                DOC( CrossSectionGeologyInspector,
                    geological_components_are_linked_to_geometry ) )
            .def( "horizons_are_valid",
                &CrossSectionGeologyInspector::horizons_are_valid, ReleaseGil(),
                DOC( CrossSectionGeologyInspector, horizons_are_valid ) )
            .def( "inspect_cross_section_geology",
                &CrossSectionGeologyInspector::inspect_cross_section_geology,
                ReleaseGil(),
                DOC( CrossSectionGeologyInspector,
                    inspect_cross_section_geology ) );

        module.def(
            "inspect_cross_section_geology",
            []( const CrossSection& cross_section ) {
                const CrossSectionGeologyInspector inspector{ cross_section };
                return inspector.inspect_cross_section_geology();
            },
            pybind11::arg( "cross_section" ), ReleaseGil(),
            "Inspect the geology of the CrossSection with a "
            "CrossSectionGeologyInspector and return the "
            "CrossSectionGeologyInspectionResult" );
    }
} // namespace geode
