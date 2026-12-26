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

#pragma once

#include <geode/basic/pimpl.hpp>

#include <geode/model/mixin/core/component_type.hpp>

#include <geode/inspector/inspection/information.hpp>

#include <geode/inspector_geosciences/inspection/common.hpp>

namespace geode
{
    class StructuralModel;
} // namespace geode

namespace geode
{
    /*!
     * Result of the inspection of the geology of a StructuralModel: the
     * components not linked to the geology, the empty geological components and
     * the invalid horizons
     */
    struct
        opengeode_inspector_geosciences_inspection_api StructuralModelGeologyInspectionResult
    {
        /*!
         * InspectionIssues of the ComponentID of the surfaces and blocks linked
         * to neither a geological collection nor a ModelBoundary, and of the
         * blocks not in any FaultBlock
         */
        InspectionIssues< ComponentID > components_not_part_of_geology{
            "Geometrical components not part of any geological components"
        };
        /*!
         * InspectionIssues of the ComponentID of the geological components
         * (faults, horizons...) without any geometrical component
         */
        InspectionIssues< ComponentID > empty_geological_components{
            "Geological components without any geometrical components"
        };
        /*!
         * InspectionIssues of the uuid of the horizons containing a closed
         * surface or a surface with a free border
         */
        InspectionIssues< uuid > invalid_horizons{
            "Horizons with invalid surfaces"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the geology of a StructuralModel: the links between its
     * geometrical components and its geological components (faults, horizons,
     * fault blocks, stratigraphic units, embedded wells), and the validity of
     * its horizons
     */
    class
        opengeode_inspector_geosciences_inspection_api StructuralModelGeologyInspector
    {
        OPENGEODE_DISABLE_COPY( StructuralModelGeologyInspector );

    public:
        /*!
         * Create the inspector of the geology of this StructuralModel, which
         * must outlive the inspector
         */
        explicit StructuralModelGeologyInspector(
            const StructuralModel& model );

        ~StructuralModelGeologyInspector();

        /*!
         * Return true if the geometrical components are linked to the geology,
         * the geological components are linked to the geometry and the horizons
         * are valid
         */
        [[nodiscard]] bool structural_model_geology_is_valid() const;

        /*!
         * Return true if every block is in a FaultBlock and every surface and
         * block is in a geological collection or a ModelBoundary
         */
        [[nodiscard]] bool geometrical_components_are_linked_to_geology() const;

        /*!
         * Return true if every geological component (fault, horizon, fault
         * block, stratigraphic unit, embedded well) contains at least one
         * geometrical component
         */
        [[nodiscard]] bool geological_components_are_linked_to_geometry() const;

        /*!
         * Return true if no horizon contains a closed surface or a surface with
         * a free border
         */
        [[nodiscard]] bool horizons_are_valid() const;

        /*!
         * Return the StructuralModelGeologyInspectionResult: every issue of the
         * geology of the model
         */
        [[nodiscard]] StructuralModelGeologyInspectionResult
            inspect_structural_model_geology() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode