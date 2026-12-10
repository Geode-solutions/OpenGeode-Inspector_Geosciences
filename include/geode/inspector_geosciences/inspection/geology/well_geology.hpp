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
    class Well;
} // namespace geode

namespace geode
{
    struct
        opengeode_inspector_geosciences_inspection_api WellGeologyInspectionResult
    {
        InspectionIssues< ComponentID > empty_geological_components{
            "Geological components without any geometrical components"
        };
        InspectionIssues< uuid > invalid_horizons{
            "Horizons with components that are not Corners"
        };
        InspectionIssues< uuid > invalid_stratigraphic_units{
            "StratigraphicUnits with components that are not Lines"
        };
        InspectionIssues< ComponentID > components_in_several_collections{
            "Lines in several StratigraphicUnits"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Class for inspecting the geology of a Well: whether every horizon and
     * stratigraphic unit holds geometrical components, and their consistency
     * (a Horizon holds only Corners, a StratigraphicUnit only Lines, and a
     * Line is in at most one StratigraphicUnit). The geology of a Well is
     * partial: Corners and Lines outside the geology are valid, and so is a
     * Corner in several Horizons (coincident tops, pinch-out).
     */
    class opengeode_inspector_geosciences_inspection_api WellGeologyInspector
    {
        OPENGEODE_DISABLE_COPY( WellGeologyInspector );

    public:
        explicit WellGeologyInspector( const Well& model );

        ~WellGeologyInspector();

        /*!
         * Checks if the well is geologically valid
         */
        [[nodiscard]] bool well_geology_is_valid() const;

        [[nodiscard]] bool geological_components_are_linked_to_geometry() const;

        [[nodiscard]] bool horizons_are_valid() const;

        [[nodiscard]] bool stratigraphic_units_are_valid() const;

        /*!
         * Checks that every Line is in at most one StratigraphicUnit (a Corner
         * may be in several Horizons).
         */
        [[nodiscard]] bool components_are_in_one_collection_at_most() const;

        [[nodiscard]] WellGeologyInspectionResult inspect_well_geology() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode
