# Copyright (c) 2019 - 2026 Geode-solutions
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to whom the Software is
# furnished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
# SOFTWARE.

"""Inspection of a Well: a valid well has no issue, and each defect of the
geology is reported by the inspector and its result."""

import geode_test_env

import opengeode as og
import opengeode_geosciences as ogg
import opengeode_inspector_geosciences_py_inspection as inspection


def check(condition, message):
    if not condition:
        raise ValueError(f"[Test] {message}")


def valid_well():
    """Chain of 5 vertices with a Corner at each end and one at the vertex 2:
    three Corners (in two Horizons) and two Lines (in two StratigraphicUnits)"""
    curve = og.EdgedCurve3D.create()
    curve_builder = og.EdgedCurveBuilder3D.create(curve)
    for vertex in range(5):
        curve_builder.create_point(og.Point3D([vertex, 0.0, vertex]))
    for vertex in range(4):
        curve_builder.create_edge_with_vertices(vertex, vertex + 1)
    well = ogg.Well(og.convert_curve_into_wire(curve, [2]))
    builder = ogg.WellBuilder(well)
    horizons = [builder.add_horizon(), builder.add_horizon()]
    units = [builder.add_stratigraphic_unit(), builder.add_stratigraphic_unit()]
    corners = [corner.id() for corner in well.corners()]
    lines = [line.id() for line in well.lines()]
    for corner, horizon in zip(corners, [0, 1, 1]):
        builder.add_corner_in_horizon(well.corner(corner), well.horizon(horizons[horizon]))
    for line, unit in zip(lines, units):
        builder.add_line_in_stratigraphic_unit(line=well.line(line), stratigraphic_unit=well.stratigraphic_unit(unit))
    return well, builder, corners, lines, horizons, units


def test_valid_well():
    well = valid_well()[0]
    inspector = inspection.WellInspector(well)
    result = inspector.inspect_well()
    check(result.nb_issues() == 0, f"valid well: {result}")
    check(repr(result) == "WellInspectionResult(nb_issues=0)", f"wrong repr {result!r}")
    check(inspector.well_geology_is_valid(), "valid well geology")
    check(inspector.wire_topology_is_valid(), "WireInspector methods are inherited")
    check(inspection.inspect_well(well).nb_issues() == 0, "inspect_well")
    check(inspection.inspect_well_geology(well).nb_issues() == 0, "inspect_well_geology")
    geology = inspection.WellGeologyInspector(well)
    check(geology.well_geology_is_valid(), "WellGeologyInspector")


def test_line_in_horizon():
    well, builder, _, lines, horizons, _ = valid_well()
    builder.add_item_in_collection(well.line(lines[0]).component_id(), well.horizon(horizons[0]).component_id())
    inspector = inspection.WellInspector(well)
    result = inspector.inspect_well()
    issues = result.geology.invalid_horizons.issues()
    check(len(issues) == 1 and issues[0] == horizons[0], "line in a Horizon")
    check(result.nb_issues() == 1, f"line in a Horizon: {result}")
    check(not inspector.horizons_are_valid(), "horizons_are_valid")
    check(inspector.stratigraphic_units_are_valid(), "stratigraphic_units_are_valid")
    check("which is not a Corner" in str(result), "message of the invalid Horizon")
    check(horizons[0].string() in str(result), "id in the message")


def test_corner_in_unit():
    well, builder, corners, _, _, units = valid_well()
    builder.add_item_in_collection(
        well.corner(corners[0]).component_id(), well.stratigraphic_unit(units[0]).component_id()
    )
    result = inspection.inspect_well(well)
    issues = result.geology.invalid_stratigraphic_units.issues()
    check(len(issues) == 1 and issues[0] == units[0], "corner in a unit")
    check("which is not a Line" in str(result), "message of the invalid unit")
    check(result.nb_issues() == 1, f"corner in a unit: {result}")


def test_several_collections():
    well, builder, _, lines, _, units = valid_well()
    builder.add_line_in_stratigraphic_unit(well.line(lines[0]), well.stratigraphic_unit(units[1]))
    inspector = inspection.WellInspector(well)
    result = inspector.inspect_well()
    issues = result.geology.components_in_several_collections.issues()
    check(len(issues) == 1 and issues[0].id == lines[0], "line in several units")
    check("is in several StratigraphicUnits" in str(result), "message of several units")
    check(not inspector.components_are_in_one_collection_at_most(), "components_are_in_one_collection_at_most")
    check(not inspector.well_geology_is_valid(), "geology is not valid")


def test_corner_in_several_horizons():
    well, builder, corners, _, horizons, _ = valid_well()
    builder.add_corner_in_horizon(well.corner(corners[0]), well.horizon(horizons[1]))
    inspector = inspection.WellInspector(well)
    check(inspector.inspect_well().nb_issues() == 0, "a Corner in several Horizons is valid")
    check(inspector.components_are_in_one_collection_at_most(), "coincident tops are allowed")
    check(inspector.well_geology_is_valid(), "geology with coincident tops is valid")


def test_empty_and_unlinked():
    well, builder, _, _, _, _ = valid_well()
    builder.add_horizon()
    builder.add_stratigraphic_unit()
    inspector = inspection.WellInspector(well)
    check(inspector.inspect_well().geology.empty_geological_components.nb_issues() == 2, "empty collections")
    check(not inspector.geological_components_are_linked_to_geometry(), "geological components not linked")


def test_partial_geology():
    well, builder, _, _, horizons, units = valid_well()
    builder.remove_horizon(well.horizon(horizons[0]))
    builder.remove_stratigraphic_unit(well.stratigraphic_unit(units[0]))
    inspector = inspection.WellInspector(well)
    check(inspector.inspect_well().nb_issues() == 0, "partial geology has no issue")
    check(inspector.well_geology_is_valid(), "partial geology is valid")
    builder.remove_horizon(well.horizon(horizons[1]))
    builder.remove_stratigraphic_unit(well.stratigraphic_unit(units[1]))
    check(inspector.well_geology_is_valid(), "a well without geology is valid")


if __name__ == "__main__":
    test_valid_well()
    test_line_in_horizon()
    test_corner_in_unit()
    test_several_collections()
    test_corner_in_several_horizons()
    test_empty_and_unlinked()
    test_partial_geology()
