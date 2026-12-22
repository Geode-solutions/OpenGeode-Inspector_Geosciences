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
    /*!
     * Result of the inspection of the geology of a Well: the empty geological
     * components, the invalid horizons and stratigraphic units, and the lines
     * in several stratigraphic units
     */
    struct
        opengeode_inspector_geosciences_inspection_api WellGeologyInspectionResult
    {
        /*!
         * InspectionIssues of the ComponentID of the horizons and stratigraphic
         * units without any geometrical component
         */
        InspectionIssues< ComponentID > empty_geological_components{
            "Geological components without any geometrical components"
        };
        /*!
         * InspectionIssues of the uuid of the horizons containing a component
         * that is not a corner
         */
        InspectionIssues< uuid > invalid_horizons{
            "Horizons with components that are not Corners"
        };
        /*!
         * InspectionIssues of the uuid of the stratigraphic units containing a
         * component that is not a line
         */
        InspectionIssues< uuid > invalid_stratigraphic_units{
            "StratigraphicUnits with components that are not Lines"
        };
        /*!
         * InspectionIssues of the ComponentID of the lines in several
         * stratigraphic units (a corner may be in several horizons)
         */
        InspectionIssues< ComponentID > components_in_several_collections{
            "Lines in several StratigraphicUnits"
        };

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };

    /*!
     * Inspection of the geology of a Well: whether every horizon and
     * stratigraphic unit holds geometrical components, and their consistency (a
     * horizon holds only corners, a stratigraphic unit only lines, and a line
     * is in at most one stratigraphic unit). The geology of a Well is partial:
     * corners and lines outside the geology are valid, and so is a corner in
     * several horizons (coincident tops, pinch-out)
     */
    class opengeode_inspector_geosciences_inspection_api WellGeologyInspector
    {
        OPENGEODE_DISABLE_COPY( WellGeologyInspector );

    public:
        /*!
         * Create the inspector of the geology of this Well, which must outlive
         * the inspector
         */
        explicit WellGeologyInspector( const Well& model );

        ~WellGeologyInspector();

        /*!
         * Return true if the geological components are linked to the geometry,
         * the horizons and stratigraphic units are valid and no line is in
         * several stratigraphic units
         */
        [[nodiscard]] bool well_geology_is_valid() const;

        /*!
         * Return true if every horizon and stratigraphic unit contains at least
         * one geometrical component
         */
        [[nodiscard]] bool geological_components_are_linked_to_geometry() const;

        /*!
         * Return true if every horizon contains only corners
         */
        [[nodiscard]] bool horizons_are_valid() const;

        /*!
         * Return true if every stratigraphic unit contains only lines
         */
        [[nodiscard]] bool stratigraphic_units_are_valid() const;

        /*!
         * Return true if every line is in at most one stratigraphic unit (a
         * corner may be in several horizons)
         */
        [[nodiscard]] bool components_are_in_one_collection_at_most() const;

        /*!
         * Return the WellGeologyInspectionResult: every issue of the geology of
         * the well
         */
        [[nodiscard]] WellGeologyInspectionResult inspect_well_geology() const;

    private:
        IMPLEMENTATION_MEMBER( impl_ );
    };
} // namespace geode
