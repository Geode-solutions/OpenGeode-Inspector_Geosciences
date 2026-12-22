/*
 * Copyright (c) 2019 - 2025 Geode-solutions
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

#include <geode/inspector/inspection/section_inspector.hpp>

#include <geode/inspector_geosciences/inspection/common.hpp>
#include <geode/inspector_geosciences/inspection/geology/cross_section_geology.hpp>

namespace geode
{
    class CrossSection;
}

namespace geode
{
    /*!
     * Result of the inspection of a CrossSection: the inspection of its Section
     * and of its geology
     */
    struct
        opengeode_inspector_geosciences_inspection_api CrossSectionInspectionResult
    {
        /*!
         * SectionInspectionResult: the inspection of the meshes and of the
         * topology of the model
         */
        SectionInspectionResult section;
        /*!
         * CrossSectionGeologyInspectionResult: the inspection of the geology of
         * the model
         */
        CrossSectionGeologyInspectionResult geology;

        [[nodiscard]] index_t nb_issues() const;

        [[nodiscard]] std::string string() const;

        [[nodiscard]] std::string inspection_type() const;
    };
    /*!
     * Complete inspection of a CrossSection: the inspection of its Section
     * (SectionInspector) and of its geology (CrossSectionGeologyInspector),
     * whose methods it also has
     */
    class opengeode_inspector_geosciences_inspection_api CrossSectionInspector
        : public AddInspectors< CrossSection,
              SectionInspector,
              CrossSectionGeologyInspector >
    {
        OPENGEODE_DISABLE_COPY( CrossSectionInspector );

    public:
        /*!
         * Create the inspector of this CrossSection, which must outlive the
         * inspector
         */
        explicit CrossSectionInspector( const CrossSection& model );

        /*!
         * Return the CrossSectionInspectionResult: the inspection of the
         * Section and of the geology of the model
         */
        [[nodiscard]] CrossSectionInspectionResult
            inspect_cross_section() const;
    };
} // namespace geode
