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

#include <geode/geosciences/explicit/representation/core/structural_model.hpp>

#include <geode/inspector_geosciences/inspection/geology/structural_model_geology.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_structural_model_geology_inspector( pybind11::module& module )
    {
        auto result =
            define_inspection_result< StructuralModelGeologyInspectionResult >(
                module, "StructuralModelGeologyInspectionResult",
                DOC( StructuralModelGeologyInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result,
            StructuralModelGeologyInspectionResult,
            components_not_part_of_geology,
            DOC( StructuralModelGeologyInspectionResult,
                components_not_part_of_geology ) );
        INSPECTION_RESULT_MEMBER( result,
            StructuralModelGeologyInspectionResult, empty_geological_components,
            DOC( StructuralModelGeologyInspectionResult,
                empty_geological_components ) );
        INSPECTION_RESULT_MEMBER( result,
            StructuralModelGeologyInspectionResult, invalid_horizons,
            DOC( StructuralModelGeologyInspectionResult, invalid_horizons ) );

        pybind11::class_< StructuralModelGeologyInspector >( module,
            "StructuralModelGeologyInspector",
            DOC( StructuralModelGeologyInspector ) )
            .def( pybind11::init< const StructuralModel& >(),
                pybind11::arg( "model" ), pybind11::keep_alive< 1, 2 >(),
                ReleaseGil(),
                DOC( StructuralModelGeologyInspector,
                    StructuralModelGeologyInspector ) ". The inspector keeps "
                                                      "the model alive" )
            .def( "structural_model_geology_is_valid",
                &StructuralModelGeologyInspector::
                    structural_model_geology_is_valid,
                ReleaseGil(),
                DOC( StructuralModelGeologyInspector,
                    structural_model_geology_is_valid ) )
            .def( "geometrical_components_are_linked_to_geology",
                &StructuralModelGeologyInspector::
                    geometrical_components_are_linked_to_geology,
                ReleaseGil(),
                DOC( StructuralModelGeologyInspector,
                    geometrical_components_are_linked_to_geology ) )
            .def( "geological_components_are_linked_to_geometry",
                &StructuralModelGeologyInspector::
                    geological_components_are_linked_to_geometry,
                ReleaseGil(),
                DOC( StructuralModelGeologyInspector,
                    geological_components_are_linked_to_geometry ) )
            .def( "horizons_are_valid",
                &StructuralModelGeologyInspector::horizons_are_valid,
                ReleaseGil(),
                DOC( StructuralModelGeologyInspector, horizons_are_valid ) )
            .def( "inspect_structural_model_geology",
                &StructuralModelGeologyInspector::
                    inspect_structural_model_geology,
                ReleaseGil(),
                DOC( StructuralModelGeologyInspector,
                    inspect_structural_model_geology ) );

        module.def(
            "inspect_structural_model_geology",
            []( const StructuralModel& model ) {
                const StructuralModelGeologyInspector inspector{ model };
                return inspector.inspect_structural_model_geology();
            },
            pybind11::arg( "model" ), ReleaseGil(),
            "Inspect the geology of the StructuralModel with a "
            "StructuralModelGeologyInspector and return the "
            "StructuralModelGeologyInspectionResult" );
    }
} // namespace geode
