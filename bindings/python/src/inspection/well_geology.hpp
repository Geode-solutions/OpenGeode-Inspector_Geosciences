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

#include <geode/geosciences/explicit/representation/core/well.hpp>

#include <geode/inspector_geosciences/inspection/geology/well_geology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_well_geology_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< WellGeologyInspectionResult >(
            module, "WellGeologyInspectionResult",
            DOC( WellGeologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            empty_geological_components,
            DOC( WellGeologyInspectionResult, empty_geological_components ) );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            invalid_horizons,
            DOC( WellGeologyInspectionResult, invalid_horizons ) );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            invalid_stratigraphic_units,
            DOC( WellGeologyInspectionResult, invalid_stratigraphic_units ) );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            components_in_several_collections,
            DOC( WellGeologyInspectionResult,
                components_in_several_collections ) );

        pybind11::class_< WellGeologyInspector >(
            module, "WellGeologyInspector", DOC( WellGeologyInspector ) )
            .def( pybind11::init< const Well& >(), pybind11::arg( "well" ),
                pybind11::keep_alive< 1, 2 >(), ReleaseGil(),
                DOC( WellGeologyInspector,
                    WellGeologyInspector ) ". The inspector keeps the Well "
                                           "alive" )
            .def( "well_geology_is_valid",
                &WellGeologyInspector::well_geology_is_valid, ReleaseGil(),
                DOC( WellGeologyInspector, well_geology_is_valid ) )
            .def( "geological_components_are_linked_to_geometry",
                &WellGeologyInspector::
                    geological_components_are_linked_to_geometry,
                ReleaseGil(),
                DOC( WellGeologyInspector,
                    geological_components_are_linked_to_geometry ) )
            .def( "horizons_are_valid",
                &WellGeologyInspector::horizons_are_valid, ReleaseGil(),
                DOC( WellGeologyInspector, horizons_are_valid ) )
            .def( "stratigraphic_units_are_valid",
                &WellGeologyInspector::stratigraphic_units_are_valid,
                ReleaseGil(),
                DOC( WellGeologyInspector, stratigraphic_units_are_valid ) )
            .def( "components_are_in_one_collection_at_most",
                &WellGeologyInspector::components_are_in_one_collection_at_most,
                ReleaseGil(),
                DOC( WellGeologyInspector,
                    components_are_in_one_collection_at_most ) )
            .def( "inspect_well_geology",
                &WellGeologyInspector::inspect_well_geology, ReleaseGil(),
                DOC( WellGeologyInspector, inspect_well_geology ) );

        module.def(
            "inspect_well_geology",
            []( const Well& well ) {
                const WellGeologyInspector inspector{ well };
                return inspector.inspect_well_geology();
            },
            pybind11::arg( "well" ), ReleaseGil(),
            "Inspect the geology of the Well with a WellGeologyInspector "
            "and return the WellGeologyInspectionResult" );
    }
} // namespace geode
