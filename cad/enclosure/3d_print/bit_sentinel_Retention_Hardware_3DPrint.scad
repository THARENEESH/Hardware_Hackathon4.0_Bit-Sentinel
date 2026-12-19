// DrillGuard 3D-Printable Retention Hardware (units: mm)
// Matches DrillGuard_Fab_CutOnly.dxf POLY[22..31]
thickness = 3.0;

module corner_pad() {
    cube([8.0, 8.0, thickness]);
}

module keeper_tab() {
    linear_extrude(height = thickness)
        polygon(points = [
            [0.0, 0.0], [4.0, 0.0], [4.0, 3.0], [14.0, 3.0],
            [14.0, 12.8], [4.0, 12.8], [4.0, 15.8], [0.0, 15.8]
        ]);
}

// 12x Corner Pads (3 rows x 4 cols, 12 mm pitch)
for (row = [0:2], col = [0:3]) {
    translate([col * 12.0, row * 12.0, 0])
        corner_pad();
}

// 2x T-Shaped Keeper Tabs
for (i = [0:1]) {
    translate([52.0, i * 20.0, 0])
        keeper_tab();
}
