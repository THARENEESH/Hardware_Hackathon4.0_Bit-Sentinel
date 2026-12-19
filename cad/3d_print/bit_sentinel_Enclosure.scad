// DrillGuard 3D-Printable Enclosure (Exact match to DrillGuard_Fab_CutOnly.dxf)
// Units: mm | External: 97 x 58 x 50 mm | Internal: 91 x 52 x 44 mm | PCB: 90 x 50 x 1.6 mm

$fn = 32;
W_in = 91.0; D_in = 52.0; H_in = 44.0;
t = 3.0;
W = W_in + 2*t; // 97.0
D = D_in + 2*t; // 58.0
H = H_in + t;   // 47.0
tab_w = 14.0;

module rslot(w, h, r) {
    hull() {
        for (sx = [-w/2 + r, w/2 - r], sy = [-h/2 + r, h/2 - r])
            translate([sx, sy]) circle(r=r);
    }
}

module unibody() {
    difference() {
        union() {
            cube([W, D, H]);
            // 4x top lid alignment tabs
            translate([W/2 - tab_w/2, 0, H]) cube([tab_w, t, t]);
            translate([W/2 - tab_w/2, D-t, H]) cube([tab_w, t, t]);
            translate([0, D/2 - tab_w/2, H]) cube([t, tab_w, t]);
            translate([W-t, D/2 - tab_w/2, H]) cube([t, tab_w, t]);
        }
        // Hollow cavity
        translate([t, t, t]) cube([W_in, D_in, H_in + 1]);
        // Front: OLED window + 4x Buzzer slots
        translate([27.0, t+1, 30.0]) rotate([90,0,0]) linear_extrude(t+2) rslot(23.6, 13.0, 1.5);
        for (i = [0:3])
            translate([63.0 + i*5.2, t+1, 29.0]) rotate([90,0,0]) linear_extrude(t+2) rslot(2.4, 18.0, 1.2);
        // Back: USB-C + 5x Vents
        translate([27.0, D+1, 18.1]) rotate([90,0,0]) linear_extrude(t+2) rslot(15.0, 9.5, 3.0);
        for (i = [0:4])
            translate([57.0 + i*5.5, D+1, 28.0]) rotate([90,0,0]) linear_extrude(t+2) rslot(2.5, 18.0, 1.25);
        // Left: ACS712 slot + Keeper slot
        translate([-1, 29.0, 27.0]) rotate([0,90,0]) rotate([0,0,90]) linear_extrude(t+2) rslot(18.0, 8.5, 4.25);
        translate([-1, 29.0, 9.25]) rotate([0,90,0]) rotate([0,0,90]) linear_extrude(t+2) rslot(10.2, 3.2, 0.4);
        // Right: IR1+MPU & IR2 slots + Keeper slot
        translate([W-t-1, 18.0, 27.0]) rotate([0,90,0]) rotate([0,0,90]) linear_extrude(t+2) rslot(14.0, 8.5, 4.25);
        translate([W-t-1, 40.0, 27.0]) rotate([0,90,0]) rotate([0,0,90]) linear_extrude(t+2) rslot(14.0, 8.5, 4.25);
        translate([W-t-1, 29.0, 9.25]) rotate([0,90,0]) rotate([0,0,90]) linear_extrude(t+2) rslot(10.2, 3.2, 0.4);
    }
    // Integrated 8x8x3 mm corner pads
    for (px = [3.5, 85.5], py = [4.0, 46.0])
        translate([px, py, t]) cube([8.0, 8.0, 3.0]);
}

module top_lid() {
    tw = 14.3; nd = 3.15;
    difference() {
        cube([W, D, t]);
        translate([W/2-tw/2, -0.1, -0.1]) cube([tw, nd+0.1, t+0.2]);
        translate([W/2-tw/2, D-nd, -0.1]) cube([tw, nd+0.1, t+0.2]);
        translate([-0.1, D/2-tw/2, -0.1]) cube([nd+0.1, tw, t+0.2]);
        translate([W-nd, D/2-tw/2, -0.1]) cube([nd+0.1, tw, t+0.2]);
        translate([77.82, 16.04, -0.1]) cylinder(d=4.0, h=t+0.2);
        translate([85.00, 16.05, -0.1]) cylinder(d=4.0, h=t+0.2);
    }
}

module keeper_tab() {
    linear_extrude(t) polygon([[0,0],[4,0],[4,3],[14,3],[14,12.8],[4,12.8],[4,15.8],[0,15.8]]);
}

unibody();
translate([W + 15, 0, 0]) top_lid();
translate([W + 15, D + 10, 0]) keeper_tab();
translate([W + 35, D + 10, 0]) keeper_tab();
