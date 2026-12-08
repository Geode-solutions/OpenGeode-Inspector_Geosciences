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

#include <geode/geosciences/explicit/representation/core/well.hpp>

#include <geode/inspector_geosciences/inspection/geology/well_geology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_well_geology_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< WellGeologyInspectionResult >(
            module, "WellGeologyInspectionResult",
            "Result of the inspection of the geology of a Well: the empty "
            "geological components, the invalid horizons and stratigraphic "
            "units, and the lines in several stratigraphic units" );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            empty_geological_components,
            "InspectionIssues of the ComponentID of the horizons and "
            "stratigraphic units without any geometrical component" );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            invalid_horizons,
            "InspectionIssues of the uuid of the horizons containing a "
            "component that is not a corner" );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            invalid_stratigraphic_units,
            "InspectionIssues of the uuid of the stratigraphic units "
            "containing a component that is not a line" );
        INSPECTION_RESULT_MEMBER( result, WellGeologyInspectionResult,
            components_in_several_collections,
            "InspectionIssues of the ComponentID of the lines in several "
            "stratigraphic units (a corner may be in several horizons)" );

        pybind11::class_< WellGeologyInspector >( module,
            "WellGeologyInspector",
            "Inspection of the geology of a Well: whether every horizon and "
            "stratigraphic unit holds geometrical components, and their "
            "consistency (a horizon holds only corners, a stratigraphic unit "
            "only lines, and a line is in at most one stratigraphic unit). "
            "The geology of a Well is partial: corners and lines outside the "
            "geology are valid, and so is a corner in several horizons" )
            .def( pybind11::init< const Well& >(), pybind11::arg( "well" ),
                pybind11::keep_alive< 1, 2 >(), ReleaseGil(),
                "Create the inspector of the geology of this Well. The "
                "inspector keeps the Well alive" )
            .def( "well_geology_is_valid",
                &WellGeologyInspector::well_geology_is_valid, ReleaseGil(),
                "Return True if the geological components are linked to the "
                "geometry, the horizons and stratigraphic units are valid "
                "and no line is in several stratigraphic units" )
            .def( "geological_components_are_linked_to_geometry",
                &WellGeologyInspector::
                    geological_components_are_linked_to_geometry,
                ReleaseGil(),
                "Return True if every horizon and stratigraphic unit "
                "contains at least one geometrical component" )
            .def( "horizons_are_valid",
                &WellGeologyInspector::horizons_are_valid, ReleaseGil(),
                "Return True if every horizon contains only corners" )
            .def( "stratigraphic_units_are_valid",
                &WellGeologyInspector::stratigraphic_units_are_valid,
                ReleaseGil(),
                "Return True if every stratigraphic unit contains only "
                "lines" )
            .def( "components_are_in_one_collection_at_most",
                &WellGeologyInspector::components_are_in_one_collection_at_most,
                ReleaseGil(),
                "Return True if every line is in at most one stratigraphic "
                "unit (a corner may be in several horizons)" )
            .def( "inspect_well_geology",
                &WellGeologyInspector::inspect_well_geology, ReleaseGil(),
                "Return the WellGeologyInspectionResult: every issue of the "
                "geology of the well" );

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
