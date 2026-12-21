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

#include <geode/inspector/inspection/wire_inspector.hpp>

#include <geode/inspector_geosciences/inspection/common.hpp>
#include <geode/inspector_geosciences/inspection/geology/well_geology.hpp>

namespace geode
{
    class Well;
}

namespace geode
{
    /*!
     * Result of the inspection of a Well: the inspection of its Wire and of its
     * geology
     */
    struct opengeode_inspector_geosciences_inspection_api WellInspectionResult
    {
        /*!
         * WireInspectionResult: the inspection of the meshes and of the
         * topology of the well
         */
        WireInspectionResult wire;
        /*!
         * WellGeologyInspectionResult: the inspection of the geology of the
         * well
         */
        WellGeologyInspectionResult geology;

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Complete inspection of a Well: the inspection of its Wire (WireInspector)
     * and of its geology (WellGeologyInspector), whose methods it also has
     */
    class opengeode_inspector_geosciences_inspection_api WellInspector
        : public AddInspectors< Well, WireInspector, WellGeologyInspector >
    {
        OPENGEODE_DISABLE_COPY( WellInspector );

    public:
        /*!
         * Create the inspector of this Well, which must outlive the inspector
         */
        explicit WellInspector( const Well& model );

        /*!
         * Return the WellInspectionResult: the inspection of the Wire and of
         * the geology of the well
         */
        [[nodiscard]] WellInspectionResult inspect_well() const;
    };
} // namespace geode
