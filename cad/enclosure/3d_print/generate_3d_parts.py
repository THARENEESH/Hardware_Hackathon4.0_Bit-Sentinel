"""DrillGuard 3D-Printable Retention Hardware Generator (Single Build Plate).

Generates watertight manifold STL, OBJ, and OpenSCAD (.scad) for ONLY:
- 12x Corner Pads: 8.00 x 8.00 x 3.00 mm (up to 3 stacked per corner = 9.0 mm lift)
- 2x T-Shaped Keeper Tabs: 14.00 x 15.80 x 3.00 mm
  (Flange: 4.00 x 15.80 mm, Neck: 10.00 x 9.80 mm, Shoulders: 3.00 mm each)

Exact match to DrillGuard_Fab_CutOnly.dxf (POLY[22..31]).
"""

from __future__ import annotations

import math
import struct
from collections import Counter
from pathlib import Path

Tri = tuple[tuple[float, float, float], tuple[float, float, float], tuple[float, float, float]]


def quad_tris(
    p0: tuple[float, float],
    p1: tuple[float, float],
    p2: tuple[float, float],
    p3: tuple[float, float],
    z: float,
    up: bool,
) -> list[Tri]:
    a = (p0[0], p0[1], z)
    b = (p1[0], p1[1], z)
    c = (p2[0], p2[1], z)
    d = (p3[0], p3[1], z)
    if up:
        return [(a, b, c), (a, c, d)]
    return [(a, c, b), (a, d, c)]


def extrude_perimeter_walls(ccw_pts: list[tuple[float, float]], z0: float, z1: float) -> list[Tri]:
    tris: list[Tri] = []
    n = len(ccw_pts)
    for i in range(n):
        x0, y0 = ccw_pts[i]
        x1, y1 = ccw_pts[(i + 1) % n]
        b0 = (x0, y0, z0)
        b1 = (x1, y1, z0)
        t1 = (x1, y1, z1)
        t0 = (x0, y0, z1)
        tris.append((b0, b1, t1))
        tris.append((b0, t1, t0))
    return tris


def make_corner_pad(ox: float, oy: float, w: float = 8.0, d: float = 8.0, h: float = 3.0) -> list[Tri]:
    pts = [(ox, oy), (ox + w, oy), (ox + w, oy + d), (ox, oy + d)]
    tris: list[Tri] = []
    tris.extend(quad_tris(*pts, z=h, up=True))
    tris.extend(quad_tris(*pts, z=0.0, up=False))
    tris.extend(extrude_perimeter_walls(pts, 0.0, h))
    return tris


def make_keeper_tab(ox: float, oy: float, h: float = 3.0) -> list[Tri]:
    """Exact T-shaped keeper tab partitioned into 4 shared-vertex quads (watertight 2-manifold)."""
    # Key X coords: 0, 4, 14; Key Y coords: 0, 3.0, 12.8, 15.8
    def p(dx: float, dy: float) -> tuple[float, float]:
        return (ox + dx, oy + dy)

    quads = [
        (p(0, 0), p(4, 0), p(4, 3.0), p(0, 3.0)),
        (p(0, 3.0), p(4, 3.0), p(4, 12.8), p(0, 12.8)),
        (p(0, 12.8), p(4, 12.8), p(4, 15.8), p(0, 15.8)),
        (p(4, 3.0), p(14, 3.0), p(14, 12.8), p(4, 12.8)),
    ]
    perimeter = [
        p(0, 0), p(4, 0), p(4, 3.0), p(14, 3.0), p(14, 12.8),
        p(4, 12.8), p(4, 15.8), p(0, 15.8), p(0, 12.8), p(0, 3.0),
    ]
    tris: list[Tri] = []
    for q in quads:
        tris.extend(quad_tris(*q, z=h, up=True))
        tris.extend(quad_tris(*q, z=0.0, up=False))
    tris.extend(extrude_perimeter_walls(perimeter, 0.0, h))
    return tris


def verify_watertight(tris: list[Tri]) -> tuple[float, int]:
    edge_counts: Counter[tuple[tuple[float, float, float], tuple[float, float, float]]] = Counter()
    vol6 = 0.0
    for a, b, c in tris:
        edge_counts[(a, b)] += 1
        edge_counts[(b, c)] += 1
        edge_counts[(c, a)] += 1
        # Signed volume * 6
        vol6 += (
            a[0] * (b[1] * c[2] - b[2] * c[1])
            - a[1] * (b[0] * c[2] - b[2] * c[0])
            + a[2] * (b[0] * c[1] - b[1] * c[0])
        )
    unmatched = sum(1 for (u, v), cnt in edge_counts.items() if edge_counts[(v, u)] != cnt or cnt != 1)
    if unmatched != 0:
        raise ValueError(f"Non-manifold mesh: {unmatched} unmatched/non-manifold edges")
    return vol6 / 6.0, len(tris)


def write_binary_stl(path: Path, tris: list[Tri], header_text: str) -> None:
    hdr = header_text.encode("ascii")[:80].ljust(80, b"\x00")
    with path.open("wb") as fh:
        fh.write(hdr)
        fh.write(struct.pack("<I", len(tris)))
        for a, b, c in tris:
            ux, uy, uz = b[0] - a[0], b[1] - a[1], b[2] - a[2]
            vx, vy, vz = c[0] - a[0], c[1] - a[1], c[2] - a[2]
            nx, ny, nz = uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx
            nl = math.sqrt(nx * nx + ny * ny + nz * nz) or 1.0
            fh.write(struct.pack("<3f", nx / nl, ny / nl, nz / nl))
            fh.write(struct.pack("<3f", *a))
            fh.write(struct.pack("<3f", *b))
            fh.write(struct.pack("<3f", *c))
            fh.write(struct.pack("<H", 0))


def write_obj(path: Path, tris: list[Tri]) -> None:
    vmap: dict[tuple[float, float, float], int] = {}
    verts: list[tuple[float, float, float]] = []
    faces: list[tuple[int, int, int]] = []
    for tri in tris:
        idxs = []
        for v in tri:
            if v not in vmap:
                vmap[v] = len(verts) + 1
                verts.append(v)
            idxs.append(vmap[v])
        faces.append((idxs[0], idxs[1], idxs[2]))
    lines = ["# DrillGuard 3D-Printable Retention Hardware (units: mm)"]
    for x, y, z in verts:
        lines.append(f"v {x:.4f} {y:.4f} {z:.4f}")
    for i, j, k in faces:
        lines.append(f"f {i} {j} {k}")
    path.write_text("\n".join(lines) + "\n", encoding="ascii")


def write_scad(path: Path) -> None:
    scad = """// DrillGuard 3D-Printable Retention Hardware (units: mm)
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
"""
    path.write_text(scad, encoding="utf-8")


def main() -> None:
    out_dir = Path(r"D:\harware hacks\DrillGuard\enclosure\3d_print")
    out_dir.mkdir(parents=True, exist_ok=True)

    all_tris: list[Tri] = []
    # 12x Corner Pads (4 cols x 3 rows at 12 mm pitch -> X=0..44, Y=0..32)
    for row in range(3):
        for col in range(4):
            pad = make_corner_pad(col * 12.0, row * 12.0)
            vol, cnt = verify_watertight(pad)
            assert abs(vol - 192.0) < 1e-4, f"Unexpected pad volume {vol}"
            all_tris.extend(pad)

    # 2x T-Shaped Keeper Tabs (at X=52..66, Y=0..35.8)
    for i in range(2):
        tab = make_keeper_tab(52.0, i * 20.0)
        vol, cnt = verify_watertight(tab)
        assert abs(vol - 483.6) < 1e-4, f"Unexpected tab volume {vol}"
        all_tris.extend(tab)

    total_vol, total_tris = verify_watertight(all_tris)
    expected_vol = 12 * 192.0 + 2 * 483.6  # 3271.2 mm^3
    print(f"Verified watertight plate: triangles={total_tris}, volume={total_vol:.2f} mm^3 (expected {expected_vol:.2f})")

    stl_path = out_dir / "DrillGuard_Retention_Hardware_3DPrint.stl"
    obj_path = out_dir / "DrillGuard_Retention_Hardware_3DPrint.obj"
    scad_path = out_dir / "DrillGuard_Retention_Hardware_3DPrint.scad"

    write_binary_stl(stl_path, all_tris, "DrillGuard 12x Corner Pads + 2x Keeper Tabs (mm)")
    write_obj(obj_path, all_tris)
    write_scad(scad_path)

    print("STL:", stl_path)
    print("OBJ:", obj_path)
    print("SCAD:", scad_path)


if __name__ == "__main__":
    main()
