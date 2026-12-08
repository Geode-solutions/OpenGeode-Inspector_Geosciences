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

#include <geode/inspector_geosciences/inspection/well_inspection.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_well_inspector( pybind11::module& module )
    {
        auto result = define_inspection_result< WellInspectionResult >( module,
            "WellInspectionResult",
            "Result of the inspection of a Well: the inspection of its Wire "
            "and of its geology" );
        INSPECTION_RESULT_MEMBER( result, WellInspectionResult, wire,
            "WireInspectionResult: the inspection of the meshes and of the "
            "topology of the well" );
        INSPECTION_RESULT_MEMBER( result, WellInspectionResult, geology,
            "WellGeologyInspectionResult: the inspection of the geology of "
            "the well" );

        pybind11::class_< WellInspector, WireInspector, WellGeologyInspector >(
            module, "WellInspector", pybind11::dynamic_attr(),
            "Complete inspection of a Well: the inspection of its Wire "
            "(WireInspector) and of its geology (WellGeologyInspector), "
            "whose methods it also has" )
            .def( pybind11::init< const Well& >(), pybind11::arg( "well" ),
                pybind11::keep_alive< 1, 2 >(), remember_model(), ReleaseGil(),
                "Create the inspector of this Well. The inspector keeps the "
                "Well alive" )
            .def( "inspect_well", &WellInspector::inspect_well, ReleaseGil(),
                "Return the WellInspectionResult: the inspection of the Wire "
                "and of the geology of the well" );

        module.def(
            "inspect_well",
            []( const Well& well ) {
                const WellInspector inspector{ well };
                return inspector.inspect_well();
            },
            pybind11::arg( "well" ), ReleaseGil(),
            "Inspect the Well with a WellInspector and return the "
            "WellInspectionResult" );
    }
} // namespace geode
