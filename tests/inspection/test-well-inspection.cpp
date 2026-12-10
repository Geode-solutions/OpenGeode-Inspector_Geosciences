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

#include <array>

#include <absl/strings/match.h>

#include <geode/basic/assert.hpp>
#include <geode/basic/logger.hpp>
#include <geode/basic/range.hpp>

#include <geode/geometry/point.hpp>

#include <geode/mesh/builder/edged_curve_builder.hpp>
#include <geode/mesh/core/edged_curve.hpp>

#include <geode/model/helpers/convert_to_wire.hpp>
#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>

#include <geode/geosciences/explicit/mixin/core/horizon.hpp>
#include <geode/geosciences/explicit/mixin/core/stratigraphic_unit.hpp>
#include <geode/geosciences/explicit/representation/builder/well_builder.hpp>
#include <geode/geosciences/explicit/representation/core/well.hpp>

#include <geode/inspector_geosciences/inspection/well_inspection.hpp>

namespace
{
    struct WellIds
    {
        std::array< geode::uuid, 3 > corners;
        std::array< geode::uuid, 2 > lines;
        std::array< geode::uuid, 2 > horizons;
        std::array< geode::uuid, 2 > units;
    };

    // Chain of 5 vertices with a Corner at each end and one at the vertex 2:
    // two Lines. The first Corner is in the first Horizon, the two others in
    // the second one, and each Line is in its own StratigraphicUnit.
    geode::Well valid_well( WellIds& ids )
    {
        auto curve = geode::EdgedCurve3D::create();
        auto curve_builder = geode::EdgedCurveBuilder3D::create( *curve );
        constexpr geode::index_t NB_VERTICES{ 5 };
        for( const auto vertex : geode::LRange{ NB_VERTICES } )
        {
            curve_builder->create_point( geode::Point3D{
                { static_cast< double >( vertex ), 0., 1. * vertex } } );
        }
        for( const auto vertex : geode::LRange{ NB_VERTICES - 1 } )
        {
            curve_builder->create_edge( vertex, vertex + 1 );
        }
        const std::array< geode::index_t, 1 > corner_vertices{ 2 };
        geode::Well well{ geode::convert_curve_into_wire(
            *curve, corner_vertices ) };
        geode::WellBuilder builder{ well };
        geode::index_t nb_corners{ 0 };
        for( const auto& corner : well.corners() )
        {
            ids.corners[nb_corners++] = corner.id();
        }
        geode::index_t nb_lines{ 0 };
        for( const auto& line : well.lines() )
        {
            ids.lines[nb_lines++] = line.id();
        }
        for( auto& horizon : ids.horizons )
        {
            horizon = builder.add_horizon();
        }
        for( auto& unit : ids.units )
        {
            unit = builder.add_stratigraphic_unit();
        }
        builder.add_corner_in_horizon(
            well.corner( ids.corners[0] ), well.horizon( ids.horizons[0] ) );
        builder.add_corner_in_horizon(
            well.corner( ids.corners[1] ), well.horizon( ids.horizons[1] ) );
        builder.add_corner_in_horizon(
            well.corner( ids.corners[2] ), well.horizon( ids.horizons[1] ) );
        builder.add_line_in_stratigraphic_unit( well.line( ids.lines[0] ),
            well.stratigraphic_unit( ids.units[0] ) );
        builder.add_line_in_stratigraphic_unit( well.line( ids.lines[1] ),
            well.stratigraphic_unit( ids.units[1] ) );
        return well;
    }

    void check_nb_issues( std::string_view label,
        geode::index_t nb_issues,
        geode::index_t expected )
    {
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            nb_issues == expected, "[", label, "] ", nb_issues,
            " issues instead of ", expected, "." );
    }

    void check_issue_id( std::string_view label,
        const geode::uuid& issue,
        const geode::uuid& expected )
    {
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            issue == expected, "[", label,
            "] Wrong component in issue: ", issue.string(), " instead of ",
            expected.string(), "." );
    }

    void check_only_issue( std::string_view label,
        const geode::WellInspector& inspector,
        geode::index_t nb_issues )
    {
        const auto result = inspector.inspect_well();
        check_nb_issues( label, result.wire.nb_issues(), 0 );
        check_nb_issues( label, result.geology.nb_issues(), nb_issues );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.well_geology_is_valid(), "[", label,
            "] The geology should not be valid." );
    }

    void check_valid_well()
    {
        WellIds ids;
        const auto well = valid_well( ids );
        const geode::WellInspector inspector{ well };
        const auto result = inspector.inspect_well();
        check_nb_issues( "valid well", result.nb_issues(), 0 );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.well_geology_is_valid() && inspector.horizons_are_valid()
                && inspector.stratigraphic_units_are_valid()
                && inspector.components_are_in_one_collection_at_most()
                && inspector.wire_topology_is_valid(),
            "[valid well] The well should be valid." );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            result.geology.inspection_type() == "Well geology inspection"
                && result.inspection_type() == "Well inspection",
            "[valid well] Wrong inspection type." );
    }

    void check_partial_geology()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        builder.remove_horizon( well.horizon( ids.horizons[0] ) );
        builder.remove_stratigraphic_unit(
            well.stratigraphic_unit( ids.units[0] ) );
        const geode::WellInspector inspector{ well };
        const auto result = inspector.inspect_well();
        check_nb_issues( "partial geology", result.nb_issues(), 0 );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.well_geology_is_valid(),
            "[partial geology] An unmarked Corner and a Line outside any "
            "StratigraphicUnit should be valid." );
    }

    void check_well_without_geology()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        builder.remove_horizon( well.horizon( ids.horizons[0] ) );
        builder.remove_horizon( well.horizon( ids.horizons[1] ) );
        builder.remove_stratigraphic_unit(
            well.stratigraphic_unit( ids.units[0] ) );
        builder.remove_stratigraphic_unit(
            well.stratigraphic_unit( ids.units[1] ) );
        const geode::WellInspector inspector{ well };
        check_nb_issues(
            "well without geology", inspector.inspect_well().nb_issues(), 0 );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.well_geology_is_valid(),
            "[well without geology] The geology should be valid." );
    }

    void check_empty_geological_components()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        const auto horizon = builder.add_horizon();
        const auto unit = builder.add_stratigraphic_unit();
        const geode::WellInspector inspector{ well };
        check_only_issue( "empty geological components", inspector, 2 );
        const auto& issues =
            inspector.inspect_well().geology.empty_geological_components;
        check_nb_issues(
            "empty geological components: components", issues.nb_issues(), 2 );
        check_issue_id( "empty horizon", issues.issues()[0].id, horizon );
        check_issue_id( "empty unit", issues.issues()[1].id, unit );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.geological_components_are_linked_to_geometry(),
            "[empty geological components] Wrong geometrical link." );
    }

    void check_line_in_horizon()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        builder.add_item_in_collection(
            well.line( ids.lines[0] ).component_id(),
            well.horizon( ids.horizons[0] ).component_id() );
        const geode::WellInspector inspector{ well };
        check_only_issue( "line in horizon", inspector, 1 );
        const auto result = inspector.inspect_well();
        const auto& issues = result.geology.invalid_horizons;
        check_nb_issues( "line in horizon: horizons", issues.nb_issues(), 1 );
        check_issue_id(
            "line in horizon", issues.issues()[0], ids.horizons[0] );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.horizons_are_valid()
                && inspector.stratigraphic_units_are_valid(),
            "[line in horizon] Wrong validity." );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            absl::StrContains( result.string(), "which is not a Corner" ),
            "[line in horizon] Wrong message: ", result.string() );
    }

    void check_corner_in_stratigraphic_unit()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        builder.add_item_in_collection(
            well.corner( ids.corners[0] ).component_id(),
            well.stratigraphic_unit( ids.units[0] ).component_id() );
        const geode::WellInspector inspector{ well };
        check_only_issue( "corner in unit", inspector, 1 );
        const auto result = inspector.inspect_well();
        const auto& issues = result.geology.invalid_stratigraphic_units;
        check_nb_issues( "corner in unit: units", issues.nb_issues(), 1 );
        check_issue_id( "corner in unit", issues.issues()[0], ids.units[0] );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.horizons_are_valid()
                && !inspector.stratigraphic_units_are_valid(),
            "[corner in unit] Wrong validity." );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            absl::StrContains( result.string(), "which is not a Line" ),
            "[corner in unit] Wrong message: ", result.string() );
    }

    void check_line_in_several_stratigraphic_units()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        builder.add_line_in_stratigraphic_unit( well.line( ids.lines[0] ),
            well.stratigraphic_unit( ids.units[1] ) );
        const geode::WellInspector inspector{ well };
        check_only_issue( "several units", inspector, 1 );
        const auto result = inspector.inspect_well();
        const auto& issues = result.geology.components_in_several_collections;
        check_nb_issues( "several units: lines", issues.nb_issues(), 1 );
        check_issue_id( "several units", issues.issues()[0].id, ids.lines[0] );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            !inspector.components_are_in_one_collection_at_most()
                && inspector.horizons_are_valid()
                && inspector.stratigraphic_units_are_valid(),
            "[several units] Wrong validity." );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            absl::StrContains(
                result.string(), "is in several StratigraphicUnits" ),
            "[several units] Wrong message: ", result.string() );
    }

    void check_corner_in_several_horizons()
    {
        WellIds ids;
        auto well = valid_well( ids );
        geode::WellBuilder builder{ well };
        builder.add_corner_in_horizon(
            well.corner( ids.corners[0] ), well.horizon( ids.horizons[1] ) );
        const geode::WellInspector inspector{ well };
        check_nb_issues( "corner in several horizons",
            inspector.inspect_well().nb_issues(), 0 );
        geode::OpenGeodeInspectorGeosciencesInspectionException::test(
            inspector.well_geology_is_valid()
                && inspector.components_are_in_one_collection_at_most(),
            "[corner in several horizons] Coincident tops should be valid." );
    }
} // namespace

int main()
{
    try
    {
        geode::OpenGeodeInspectorGeosciencesInspectionLibrary::initialize();
        geode::Logger::set_level( geode::Logger::LEVEL::debug );

        check_valid_well();
        check_partial_geology();
        check_well_without_geology();
        check_empty_geological_components();
        check_line_in_horizon();
        check_corner_in_stratigraphic_unit();
        check_line_in_several_stratigraphic_units();
        check_corner_in_several_horizons();

        geode::Logger::info( "TEST SUCCESS" );
        return 0;
    }
    catch( ... )
    {
        return geode::geode_lippincott();
    }
}
