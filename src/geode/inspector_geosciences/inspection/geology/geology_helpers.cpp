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

#include <geode/inspector_geosciences/inspection/geology/geology_helpers.hpp>

#include <geode/model/mixin/core/block.hpp>
#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>
#include <geode/model/mixin/core/model_boundary.hpp>
#include <geode/model/mixin/core/surface.hpp>

#include <geode/geosciences/explicit/mixin/core/fault.hpp>
#include <geode/geosciences/explicit/mixin/core/fault_block.hpp>
#include <geode/geosciences/explicit/mixin/core/horizon.hpp>
#include <geode/geosciences/explicit/mixin/core/stratigraphic_unit.hpp>
#include <geode/geosciences/explicit/representation/core/cross_section.hpp>
#include <geode/geosciences/explicit/representation/core/structural_model.hpp>
#include <geode/geosciences/explicit/representation/core/well.hpp>

namespace
{
    template < typename Model >
    [[nodiscard]] bool component_is_linked_to_geology(
        const Model& model, const geode::uuid& component_id )
    {
        for( const auto& collection : model.collections( component_id ) )
        {
            if( geode::internal::is_geological_collection< Model::dim >(
                    collection.type )
                || collection.type
                       == geode::ModelBoundary<
                           Model::dim >::component_type_static() )
            {
                return true;
            }
        }
        return false;
    }

    template < typename Model, typename ComponentRange >
    [[nodiscard]] bool components_are_linked_to_geology(
        const Model& model, ComponentRange component_range )
    {
        for( const auto& component : component_range )
        {
            if( !component_is_linked_to_geology( model, component.id() ) )
            {
                return false;
            }
        }
        return true;
    }

    template < typename Model, typename ComponentRange >
    void add_components_not_linked_to_geology( const Model& model,
        geode::InspectionIssues< geode::ComponentID >& issues,
        ComponentRange component_range )
    {
        for( const auto& component : component_range )
        {
            if( !component_is_linked_to_geology( model, component.id() ) )
            {
                issues.add_issue( component.component_id(),
                    absl::StrCat( component.component_type().get(), " ",
                        geode::internal::component_identification_to_string(
                            component ),
                        " is not linked to any geological collection" ) );
            }
        }
    }

    template < typename Model, typename CollectionRange >
    [[nodiscard]] bool collections_have_items(
        const Model& model, CollectionRange collection_range )
    {
        for( const auto& collection : collection_range )
        {
            if( model.nb_items( collection.id() ) == 0 )
            {
                return false;
            }
        }
        return true;
    }

    template < typename Model, typename CollectionRange >
    void add_collections_without_items( const Model& model,
        geode::InspectionIssues< geode::ComponentID >& issues,
        CollectionRange collection_range )
    {
        for( const auto& collection : collection_range )
        {
            if( model.nb_items( collection.id() ) == 0 )
            {
                issues.add_issue( collection.component_id(),
                    absl::StrCat( collection.component_type().get(), " ",
                        geode::internal::component_identification_to_string(
                            collection ),
                        " has no geometrical component" ) );
            }
        }
    }
} // namespace

namespace geode
{
    namespace internal
    {
        template <>
        bool opengeode_inspector_geosciences_inspection_api
            model_geometrical_components_are_linked_to_geology(
                const CrossSection& model )
        {
            return ::components_are_linked_to_geology( model, model.lines() )
                   && ::components_are_linked_to_geology(
                       model, model.surfaces() );
        }

        template <>
        bool opengeode_inspector_geosciences_inspection_api
            model_geometrical_components_are_linked_to_geology(
                const StructuralModel& model )
        {
            return ::components_are_linked_to_geology( model, model.surfaces() )
                   && ::components_are_linked_to_geology(
                       model, model.blocks() );
        }

        template <>
        void opengeode_inspector_geosciences_inspection_api
            add_model_geometrical_components_not_linked_to_geology(
                const CrossSection& model,
                InspectionIssues< ComponentID >& issues )
        {
            ::add_components_not_linked_to_geology(
                model, issues, model.lines() );
            ::add_components_not_linked_to_geology(
                model, issues, model.surfaces() );
        }

        template <>
        void opengeode_inspector_geosciences_inspection_api
            add_model_geometrical_components_not_linked_to_geology(
                const StructuralModel& model,
                InspectionIssues< ComponentID >& issues )
        {
            ::add_components_not_linked_to_geology(
                model, issues, model.surfaces() );
            ::add_components_not_linked_to_geology(
                model, issues, model.blocks() );
        }

        template <>
        bool opengeode_inspector_geosciences_inspection_api
            is_geological_collection< 1 >( const ComponentType& component_type )
        {
            return component_type
                       == StratigraphicUnit< 1 >::component_type_static()
                   || component_type == Horizon< 1 >::component_type_static();
        }

        template <>
        bool opengeode_inspector_geosciences_inspection_api
            model_geometrical_components_are_linked_to_geology(
                const Well& model )
        {
            return ::components_are_linked_to_geology( model, model.corners() )
                   && ::components_are_linked_to_geology(
                       model, model.lines() );
        }

        template <>
        void opengeode_inspector_geosciences_inspection_api
            add_model_geometrical_components_not_linked_to_geology(
                const Well& model, InspectionIssues< ComponentID >& issues )
        {
            ::add_components_not_linked_to_geology(
                model, issues, model.corners() );
            ::add_components_not_linked_to_geology(
                model, issues, model.lines() );
        }

        template < typename Model >
        bool model_geological_components_are_linked_to_geometry(
            const Model& model )
        {
            return ::collections_have_items( model, model.fault_blocks() )
                   && ::collections_have_items( model, model.faults() )
                   && ::collections_have_items( model, model.horizons() )
                   && ::collections_have_items(
                       model, model.stratigraphic_units() );
        }

        template < typename Model >
        void add_model_geological_components_not_linked_to_geometry(
            const Model& model, InspectionIssues< ComponentID >& issues )
        {
            ::add_collections_without_items(
                model, issues, model.fault_blocks() );
            ::add_collections_without_items( model, issues, model.faults() );
            ::add_collections_without_items( model, issues, model.horizons() );
            ::add_collections_without_items(
                model, issues, model.stratigraphic_units() );
        }

        template <>
        bool opengeode_inspector_geosciences_inspection_api
            model_geological_components_are_linked_to_geometry(
                const Well& model )
        {
            return ::collections_have_items( model, model.horizons() )
                   && ::collections_have_items(
                       model, model.stratigraphic_units() );
        }

        template <>
        void opengeode_inspector_geosciences_inspection_api
            add_model_geological_components_not_linked_to_geometry(
                const Well& model, InspectionIssues< ComponentID >& issues )
        {
            ::add_collections_without_items( model, issues, model.horizons() );
            ::add_collections_without_items(
                model, issues, model.stratigraphic_units() );
        }

        template < index_t dimension >
        bool is_geological_collection( const ComponentType& component_type )
        {
            return component_type == Fault< dimension >::component_type_static()
                   || component_type
                          == FaultBlock< dimension >::component_type_static()
                   || component_type
                          == StratigraphicUnit<
                              dimension >::component_type_static()
                   || component_type
                          == Horizon< dimension >::component_type_static();
        }

        template bool opengeode_inspector_geosciences_inspection_api
            is_geological_collection< 2 >( const ComponentType& );
        template bool opengeode_inspector_geosciences_inspection_api
            is_geological_collection< 3 >( const ComponentType& );

        template bool opengeode_inspector_geosciences_inspection_api
            model_geological_components_are_linked_to_geometry(
                const StructuralModel& );
        template bool opengeode_inspector_geosciences_inspection_api
            model_geological_components_are_linked_to_geometry(
                const CrossSection& );
        template void opengeode_inspector_geosciences_inspection_api
            add_model_geological_components_not_linked_to_geometry(
                const StructuralModel&, InspectionIssues< ComponentID >& );
        template void opengeode_inspector_geosciences_inspection_api
            add_model_geological_components_not_linked_to_geometry(
                const CrossSection&, InspectionIssues< ComponentID >& );
    } // namespace internal
} // namespace geode