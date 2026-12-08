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

#include <geode/inspector_geosciences/inspection/geology/well_geology.hpp>

#include <optional>

#include <geode/basic/logger.hpp>
#include <geode/basic/pimpl_impl.hpp>

#include <geode/model/mixin/core/corner.hpp>
#include <geode/model/mixin/core/line.hpp>

#include <geode/geosciences/explicit/mixin/core/horizon.hpp>
#include <geode/geosciences/explicit/mixin/core/stratigraphic_unit.hpp>
#include <geode/geosciences/explicit/representation/core/well.hpp>

#include <geode/inspector_geosciences/inspection/geology/geology_helpers.hpp>

namespace
{
    template < typename Collection >
    [[nodiscard]] std::optional< std::string > collection_invalidity(
        const geode::Well& well,
        const Collection& collection,
        const geode::ComponentType& expected_item_type )
    {
        for( const auto& item : well.items( collection.id() ) )
        {
            if( item.type != expected_item_type )
            {
                return absl::StrCat( collection.component_type().get(), " ",
                    geode::internal::component_identification_to_string(
                        collection ),
                    " is invalid: it contains ", item.string(),
                    " which is not a ", expected_item_type.get() );
            }
        }
        return std::nullopt;
    }

    [[nodiscard]] bool is_in_several_collections( const geode::Well& well,
        const geode::uuid& component_id,
        const geode::ComponentType& collection_type )
    {
        geode::index_t nb_collections{ 0 };
        for( const auto& collection : well.collections( component_id ) )
        {
            if( collection.type == collection_type )
            {
                nb_collections++;
            }
        }
        return nb_collections > 1;
    }
} // namespace

namespace geode
{
    index_t WellGeologyInspectionResult::nb_issues() const
    {
        return components_not_part_of_geology.nb_issues()
               + empty_geological_components.nb_issues()
               + invalid_horizons.nb_issues()
               + invalid_stratigraphic_units.nb_issues()
               + components_in_several_collections.nb_issues();
    }

    std::string WellGeologyInspectionResult::string() const
    {
        return absl::StrCat( components_not_part_of_geology.string(),
            empty_geological_components.string(), invalid_horizons.string(),
            invalid_stratigraphic_units.string(),
            components_in_several_collections.string() );
    }

    std::string WellGeologyInspectionResult::inspection_type() const
    {
        return "Well geology inspection";
    }

    class WellGeologyInspector::Impl
    {
    public:
        Impl( const Well& model ) : model_( model ) {}

        [[nodiscard]] bool well_geology_is_valid() const
        {
            return geometrical_components_are_linked_to_geology()
                   && geological_components_are_linked_to_geometry()
                   && horizons_are_valid() && stratigraphic_units_are_valid()
                   && components_are_in_one_collection_at_most();
        }

        [[nodiscard]] bool geometrical_components_are_linked_to_geology() const
        {
            return internal::model_geometrical_components_are_linked_to_geology<
                Well >( model_ );
        }

        [[nodiscard]] bool geological_components_are_linked_to_geometry() const
        {
            return internal::model_geological_components_are_linked_to_geometry(
                model_ );
        }

        [[nodiscard]] bool horizons_are_valid() const
        {
            for( const auto& horizon : model_.horizons() )
            {
                if( horizon_invalidity( horizon ) )
                {
                    return false;
                }
            }
            return true;
        }

        [[nodiscard]] bool stratigraphic_units_are_valid() const
        {
            for( const auto& unit : model_.stratigraphic_units() )
            {
                if( stratigraphic_unit_invalidity( unit ) )
                {
                    return false;
                }
            }
            return true;
        }

        [[nodiscard]] bool components_are_in_one_collection_at_most() const
        {
            for( const auto& corner : model_.corners() )
            {
                if( corner_is_in_several_horizons( corner ) )
                {
                    return false;
                }
            }
            for( const auto& line : model_.lines() )
            {
                if( line_is_in_several_stratigraphic_units( line ) )
                {
                    return false;
                }
            }
            return true;
        }

        [[nodiscard]] WellGeologyInspectionResult inspect_well_geology() const
        {
            WellGeologyInspectionResult result;
            internal::add_model_geometrical_components_not_linked_to_geology(
                model_, result.components_not_part_of_geology );
            internal::add_model_geological_components_not_linked_to_geometry(
                model_, result.empty_geological_components );
            for( const auto& horizon : model_.horizons() )
            {
                if( auto invalidity = horizon_invalidity( horizon ) )
                {
                    result.invalid_horizons.add_issue(
                        horizon.id(), invalidity.value() );
                }
            }
            for( const auto& unit : model_.stratigraphic_units() )
            {
                if( auto invalidity = stratigraphic_unit_invalidity( unit ) )
                {
                    result.invalid_stratigraphic_units.add_issue(
                        unit.id(), invalidity.value() );
                }
            }
            for( const auto& corner : model_.corners() )
            {
                if( corner_is_in_several_horizons( corner ) )
                {
                    result.components_in_several_collections.add_issue(
                        corner.component_id(),
                        absl::StrCat( "Corner ",
                            internal::component_identification_to_string(
                                corner ),
                            " is in several Horizons" ) );
                }
            }
            for( const auto& line : model_.lines() )
            {
                if( line_is_in_several_stratigraphic_units( line ) )
                {
                    result.components_in_several_collections.add_issue(
                        line.component_id(),
                        absl::StrCat( "Line ",
                            internal::component_identification_to_string(
                                line ),
                            " is in several StratigraphicUnits" ) );
                }
            }
            return result;
        }

    private:
        std::optional< std::string > horizon_invalidity(
            const Horizon1D& horizon ) const
        {
            return collection_invalidity(
                model_, horizon, Corner1D::component_type_static() );
        }

        std::optional< std::string > stratigraphic_unit_invalidity(
            const StratigraphicUnit1D& unit ) const
        {
            return collection_invalidity(
                model_, unit, Line1D::component_type_static() );
        }

        bool corner_is_in_several_horizons( const Corner1D& corner ) const
        {
            return is_in_several_collections(
                model_, corner.id(), Horizon1D::component_type_static() );
        }

        bool line_is_in_several_stratigraphic_units( const Line1D& line ) const
        {
            return is_in_several_collections( model_, line.id(),
                StratigraphicUnit1D::component_type_static() );
        }

    private:
        const Well& model_;
    };

    WellGeologyInspector::WellGeologyInspector( const Well& model )
        : impl_( model )
    {
    }

    WellGeologyInspector::~WellGeologyInspector() = default;

    bool WellGeologyInspector::well_geology_is_valid() const
    {
        return impl_->well_geology_is_valid();
    }

    bool WellGeologyInspector::geometrical_components_are_linked_to_geology()
        const
    {
        return impl_->geometrical_components_are_linked_to_geology();
    }

    bool WellGeologyInspector::geological_components_are_linked_to_geometry()
        const
    {
        return impl_->geological_components_are_linked_to_geometry();
    }

    bool WellGeologyInspector::horizons_are_valid() const
    {
        return impl_->horizons_are_valid();
    }

    bool WellGeologyInspector::stratigraphic_units_are_valid() const
    {
        return impl_->stratigraphic_units_are_valid();
    }

    bool WellGeologyInspector::components_are_in_one_collection_at_most() const
    {
        return impl_->components_are_in_one_collection_at_most();
    }

    WellGeologyInspectionResult
        WellGeologyInspector::inspect_well_geology() const
    {
        return impl_->inspect_well_geology();
    }
} // namespace geode
