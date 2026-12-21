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

#include <geode/inspector_geosciences/inspection/structural_model_inspection.hpp>

#include <geode/inspector/bindings/python/inspection_helpers.hpp>

namespace geode
{
    void define_structural_model_inspector( pybind11::module& module )
    {
        auto result =
            define_inspection_result< StructuralModelInspectionResult >( module,
                "StructuralModelInspectionResult",
                DOC( StructuralModelInspectionResult ) );
        INSPECTION_RESULT_MEMBER( result, StructuralModelInspectionResult, brep,
            DOC( StructuralModelInspectionResult, brep ) );
        INSPECTION_RESULT_MEMBER( result, StructuralModelInspectionResult,
            geology, DOC( StructuralModelInspectionResult, geology ) );

        pybind11::class_< StructuralModelInspector, BRepInspector,
            StructuralModelGeologyInspector >( module,
            "StructuralModelInspector", pybind11::dynamic_attr(),
            DOC( StructuralModelInspector ) )
            .def( pybind11::init< const StructuralModel& >(),
                pybind11::arg( "model" ), pybind11::keep_alive< 1, 2 >(),
                remember_model(), ReleaseGil(),
                DOC( StructuralModelInspector,
                    StructuralModelInspector ) ". The inspector keeps the "
                                               "model alive" )
            .def( "inspect_structural_model",
                &StructuralModelInspector::inspect_structural_model,
                ReleaseGil(),
                DOC( StructuralModelInspector, inspect_structural_model ) );

        module.def(
            "inspect_structural_model",
            []( const StructuralModel& model ) {
                const StructuralModelInspector inspector{ model };
                return inspector.inspect_structural_model();
            },
            pybind11::arg( "model" ), ReleaseGil(),
            "Inspect the StructuralModel with a StructuralModelInspector and "
            "return the StructuralModelInspectionResult" );
    }
} // namespace geode
