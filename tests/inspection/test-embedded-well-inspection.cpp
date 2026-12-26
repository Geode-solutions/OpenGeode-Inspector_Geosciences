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

#include <string_view>

#include <absl/algorithm/container.h>
#include <absl/types/span.h>

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/range.hpp>

#include <geode/model/mixin/core/line.hpp>

#include <geode/geosciences/explicit/mixin/core/embedded_well.hpp>
#include <geode/geosciences/explicit/representation/builder/cross_section_builder.hpp>
#include <geode/geosciences/explicit/representation/builder/structural_model_builder.hpp>
#include <geode/geosciences/explicit/representation/core/cross_section.hpp>
#include <geode/geosciences/explicit/representation/core/structural_model.hpp>

#include <geode/inspector_geosciences/inspection/geology/cross_section_geology.hpp>
#include <geode/inspector_geosciences/inspection/geology/structural_model_geology.hpp>

namespace
{
    void check_issues( std::string_view label,
        const geode::InspectionIssues< geode::ComponentID >& issues,
        absl::Span< const geode::ComponentID > expected )
    {
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            issues.nb_issues() == expected.size(), "[", label, "] ",
            issues.nb_issues(), " issues instead of ", expected.size(), ".\n",
            issues.string() );
        for( const auto issue : geode::Indices{ expected } )
        {
            geode::OpenGeodeInspectorGeosciencesInspectionException::test(
                issues.issues()[issue] == expected[issue], "[", label,
                "] Wrong component in issue: ", issues.issues()[issue].string(),
                " instead of ", expected[issue].string(), "." );
        }
    }

    geode::StructuralModelGeologyInspectionResult inspect_geology(
        const geode::StructuralModelGeologyInspector& inspector )
    {
        return inspector.inspect_structural_model_geology();
    }

    geode::CrossSectionGeologyInspectionResult inspect_geology(
        const geode::CrossSectionGeologyInspector& inspector )
    {
        return inspector.inspect_cross_section_geology();
    }

    template < typename Model, typename Builder, typename Inspector >
    void test_empty_well( std::string_view label )
    {
        Model model;
        Builder builder{ model };
        const auto& well = model.embedded_well( builder.add_embedded_well() );
        const Inspector inspector{ model };
        const auto empty_result = inspect_geology( inspector );
        check_issues( label, empty_result.empty_geological_components,
            { well.component_id() } );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            empty_result.nb_issues() == 1, "[", label,
            "] The empty well should be the only issue." );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.geological_components_are_linked_to_geometry(), "[",
            label, "] An empty well should not be linked to the geometry." );

        builder.add_line_in_embedded_well(
            model.line( builder.add_line() ), well );
        const auto result = inspect_geology( inspector );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            result.nb_issues() == 0, "[", label,
            "] A well with a Line should have no issue, not:\n",
            result.string() );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.geological_components_are_linked_to_geometry(), "[",
            label, "] A well with a Line should be linked to the geometry." );
    }

    void test_well_line_in_cross_section()
    {
        geode::CrossSection model;
        geode::CrossSectionBuilder builder{ model };
        const auto& line = model.line( builder.add_line() );
        const geode::CrossSectionGeologyInspector inspector{ model };
        check_issues( "line in no collection",
            inspect_geology( inspector ).components_not_part_of_geology,
            { line.component_id() } );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.geometrical_components_are_linked_to_geology(),
            "[line in no collection] The Line should not be linked to the "
            "geology." );

        builder.add_line_in_embedded_well(
            line, model.embedded_well( builder.add_embedded_well() ) );
        check_issues( "line in well",
            inspect_geology( inspector ).components_not_part_of_geology, {} );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.geometrical_components_are_linked_to_geology(),
            "[line in well] The Line should be linked to the geology." );
    }

    void test_other_line_in_cross_section()
    {
        geode::CrossSection model;
        geode::CrossSectionBuilder builder{ model };
        builder.add_line_in_embedded_well( model.line( builder.add_line() ),
            model.embedded_well( builder.add_embedded_well() ) );
        const auto& other_line = model.line( builder.add_line() );
        const geode::CrossSectionGeologyInspector inspector{ model };
        check_issues( "other line",
            inspect_geology( inspector ).components_not_part_of_geology,
            { other_line.component_id() } );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.geometrical_components_are_linked_to_geology(),
            "[other line] The Line outside the well should not be linked to "
            "the geology." );
    }

    void test_other_line_in_structural_model()
    {
        geode::StructuralModel model;
        geode::StructuralModelBuilder builder{ model };
        builder.add_line_in_embedded_well( model.line( builder.add_line() ),
            model.embedded_well( builder.add_embedded_well() ) );
        const auto& other_line = model.line( builder.add_line() );
        const geode::StructuralModelGeologyInspector inspector{ model };
        const auto result = inspect_geology( inspector );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !absl::c_linear_search(
                result.components_not_part_of_geology.issues(),
                other_line.component_id() ),
            "[other line in structural model] The Line outside the well "
            "should not be reported as not part of the geology." );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.structural_model_geology_is_valid(),
            "[other line in structural model] Lines should not be required to "
            "be linked to the geology." );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorGeosciencesInspectionLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::debug );

        test_empty_well< geode::StructuralModel, geode::StructuralModelBuilder,
            geode::StructuralModelGeologyInspector >(
            "empty well in structural model" );
        test_empty_well< geode::CrossSection, geode::CrossSectionBuilder,
            geode::CrossSectionGeologyInspector >(
            "empty well in cross section" );
        test_well_line_in_cross_section();
        test_other_line_in_cross_section();
        test_other_line_in_structural_model();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
