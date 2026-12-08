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

#include <geode/inspector_geosciences/inspection/well_inspection.hpp>

#include <async++.h>

#include <geode/basic/logger.hpp>

namespace geode
{
    index_t WellInspectionResult::nb_issues() const
    {
        return wire.nb_issues() + geology.nb_issues();
    }

    std::string WellInspectionResult::string() const
    {
        return absl::StrCat( wire.string(), geology.string() );
    }

    std::string WellInspectionResult::inspection_type() const
    {
        return "Well inspection";
    }

    WellInspector::WellInspector( const Well& model )
        : AddInspectors< Well, WireInspector, WellGeologyInspector >{ model }
    {
    }

    WellInspectionResult WellInspector::inspect_well() const
    {
        WellInspectionResult result;
        async::parallel_invoke(
            [&result, this] {
                result.wire = this->inspect_wire();
            },
            [&result, this] {
                result.geology = this->inspect_well_geology();
            } );
        return result;
    }
} // namespace geode
