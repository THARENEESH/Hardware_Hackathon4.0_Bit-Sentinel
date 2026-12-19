"""DrillGuard Enclosure - Parametric Laser-Cut DXF & Preview Generator.

Sized for:
- PCB: 90.0 x 50.0 x 1.6 mm (KiCad Board Statistics, 0 NPTH mounting holes)
- OLED: 27.0 x 24.0 mm (2.7 x 2.4 cm) module mounted inside Front wall
- Acrylic: 3.0 mm nominal (configurable via --thickness, --kerf)

DXF Layers:
- CUT (Red, ACI 1): closed POLYLINE + CIRCLE laser through-cuts
- ENGRAVE (Blue, ACI 5): vector engrave / alignment marks
- GUIDE (Green, ACI 3): non-cut reference only
"""

from __future__ import annotations

import argparse
import math
from pathlib import Path
from typing import Iterable

from PIL import Image, ImageDraw, ImageFont

LAYERS = {
    "CUT": (1, (239, 68, 68)),
    "ENGRAVE": (5, (56, 189, 248)),
    "GUIDE": (3, (34, 197, 94)),
}


class DrawingCollector:
    """Collects 2D polylines and circles in millimeters and exports laser-ready DXF/SVG/PNG."""

    def __init__(self) -> None:
        self.polylines: list[tuple[str, list[tuple[float, float]], bool]] = []
        self.circles: list[tuple[str, float, float, float]] = []
        self.labels: list[tuple[float, float, str]] = []

    def add_poly(self, layer: str, pts: Iterable[tuple[float, float]], closed: bool = False) -> None:
        raw = [(float(x), float(y)) for x, y in pts]
        # Deduplicate consecutive identical points for clean laser paths
        cleaned: list[tuple[float, float]] = []
        for x, y in raw:
            if not cleaned or math.hypot(x - cleaned[-1][0], y - cleaned[-1][1]) > 1e-5:
                cleaned.append((x, y))
        if closed and len(cleaned) >= 2 and math.hypot(cleaned[0][0] - cleaned[-1][0], cleaned[0][1] - cleaned[-1][1]) < 1e-5:
            cleaned.pop()
        if len(cleaned) >= 2:
            self.polylines.append((layer, cleaned, closed))

    def add_rect(self, layer: str, x: float, y: float, w: float, h: float) -> None:
        self.add_poly(layer, [(x, y), (x + w, y), (x + w, y + h), (x, y + h)], closed=True)

    def add_round_rect(
        self, layer: str, cx: float, cy: float, w: float, h: float, r: float, segs: int = 8
    ) -> None:
        r = min(r, w / 2.0, h / 2.0)
        if r <= 1e-4:
            self.add_rect(layer, cx - w / 2.0, cy - h / 2.0, w, h)
            return
        hx, hy = w / 2.0 - r, h / 2.0 - r
        corners = [
            (cx + hx, cy + hy, 0.0, math.pi / 2.0),
            (cx - hx, cy + hy, math.pi / 2.0, math.pi),
            (cx - hx, cy - hy, math.pi, 1.5 * math.pi),
            (cx + hx, cy - hy, 1.5 * math.pi, 2.0 * math.pi),
        ]
        pts: list[tuple[float, float]] = []
        for ccx, ccy, a0, a1 in corners:
            for i in range(segs + 1):
                a = a0 + (a1 - a0) * (i / segs)
                pts.append((ccx + r * math.cos(a), ccy + r * math.sin(a)))
        self.add_poly(layer, pts, closed=True)

    def add_circle(self, layer: str, cx: float, cy: float, r: float) -> None:
        self.circles.append((layer, float(cx), float(cy), float(r)))

    def add_label(self, x: float, y: float, text: str) -> None:
        self.labels.append((float(x), float(y), text))

    def bounds(self) -> tuple[float, float, float, float]:
        xs, ys = [], []
        for _, pts, _ in self.polylines:
            for x, y in pts:
                xs.append(x)
                ys.append(y)
        for _, cx, cy, r in self.circles:
            xs.extend([cx - r, cx + r])
            ys.extend([cy - r, cy + r])
        if not xs:
            return 0.0, 0.0, 100.0, 100.0
        return min(xs), min(ys), max(xs), max(ys)

    def audit_laser_ready(self) -> dict[str, int]:
        """Verify all CUT polylines are closed and contain zero degenerate segments."""
        open_cuts = 0
        degenerate = 0
        for layer, pts, closed in self.polylines:
            if layer == "CUT" and not closed:
                open_cuts += 1
            n = len(pts)
            for i in range(n if closed else n - 1):
                x1, y1 = pts[i]
                x2, y2 = pts[(i + 1) % n]
                if math.hypot(x2 - x1, y2 - y1) < 1e-4:
                    degenerate += 1
        if open_cuts > 0 or degenerate > 0:
            raise ValueError(f"DXF geometry audit failed: open_cuts={open_cuts}, degenerate={degenerate}")
        return {"polylines": len(self.polylines), "circles": len(self.circles), "open_cuts": open_cuts}

    def export_dxf(self, path: Path, cut_only: bool = False, include_guide: bool = False) -> None:
        """Write AutoCAD R12 DXF with true closed POLYLINE loops (optimal for laser CAM)."""
        active_layers = {
            k: v for k, v in LAYERS.items()
            if (k == "CUT") or (not cut_only and (k != "GUIDE" or include_guide))
        }
        lines: list[str] = [
            "0", "SECTION",
            "2", "HEADER",
            "9", "$INSUNITS", "70", "4",  # Millimeters
            "0", "ENDSEC",
            "0", "SECTION",
            "2", "TABLES",
            "0", "TABLE",
            "2", "LAYER",
            "70", str(len(active_layers)),
        ]
        for lname, (aci, _) in active_layers.items():
            lines.extend([
                "0", "LAYER",
                "2", lname,
                "70", "0",
                "62", str(aci),
                "6", "CONTINUOUS",
            ])
        lines.extend(["0", "ENDTAB", "0", "ENDSEC", "0", "SECTION", "2", "ENTITIES"])

        for layer, pts, closed in self.polylines:
            if layer not in active_layers:
                continue
            lines.extend([
                "0", "POLYLINE",
                "8", layer,
                "66", "1",
                "70", "1" if closed else "0",
                "10", "0.0", "20", "0.0", "30", "0.0",
            ])
            for x, y in pts:
                lines.extend([
                    "0", "VERTEX",
                    "8", layer,
                    "10", f"{x:.4f}", "20", f"{y:.4f}", "30", "0.0",
                ])
            lines.extend(["0", "SEQEND", "8", layer])

        for layer, cx, cy, r in self.circles:
            if layer not in active_layers:
                continue
            lines.extend([
                "0", "CIRCLE",
                "8", layer,
                "10", f"{cx:.4f}", "20", f"{cy:.4f}", "30", "0.0",
                "40", f"{r:.4f}",
            ])

        lines.extend(["0", "ENDSEC", "0", "EOF"])
        path.write_text("\n".join(lines) + "\n", encoding="ascii")

    def export_svg(self, path: Path) -> None:
        x0, y0, x1, y1 = self.bounds()
        pad = 10.0
        vw = (x1 - x0) + 2 * pad
        vh = (y1 - y0) + 2 * pad
        elems: list[str] = []
        for layer, pts, closed in self.polylines:
            _, rgb = LAYERS[layer]
            stroke = f"rgb({rgb[0]},{rgb[1]},{rgb[2]})"
            pstr = " ".join(f"{x - x0 + pad:.3f},{vh - (y - y0 + pad):.3f}" for x, y in pts)
            tag = "polygon" if closed else "polyline"
            elems.append(f'<{tag} points="{pstr}" fill="none" stroke="{stroke}" stroke-width="0.35"/>')
        for layer, cx, cy, r in self.circles:
            _, rgb = LAYERS[layer]
            stroke = f"rgb({rgb[0]},{rgb[1]},{rgb[2]})"
            elems.append(
                f'<circle cx="{cx - x0 + pad:.3f}" cy="{vh - (cy - y0 + pad):.3f}" r="{r:.3f}" '
                f'fill="none" stroke="{stroke}" stroke-width="0.35"/>'
            )
        svg = (
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{vw:.2f}mm" height="{vh:.2f}mm" '
            f'viewBox="0 0 {vw:.3f} {vh:.3f}">\n'
            f'<rect width="100%" height="100%" fill="#0f172a"/>\n'
            + "\n".join(elems)
            + "\n</svg>\n"
        )
        path.write_text(svg, encoding="utf-8")

    def export_png(self, path: Path, px_per_mm: float = 8.0) -> None:
        x0, y0, x1, y1 = self.bounds()
        pad = 14.0
        w_px = int(((x1 - x0) + 2 * pad) * px_per_mm)
        h_px = int(((y1 - y0) + 2 * pad) * px_per_mm)
        img = Image.new("RGB", (w_px, h_px), (15, 23, 42))
        draw = ImageDraw.Draw(img)

        def tx(x: float, y: float) -> tuple[float, float]:
            return (x - x0 + pad) * px_per_mm, h_px - (y - y0 + pad) * px_per_mm

        for layer, pts, closed in self.polylines:
            _, rgb = LAYERS[layer]
            width = 2 if layer in ("CUT", "ENGRAVE") else 1
            mapped = [tx(x, y) for x, y in pts]
            if closed:
                mapped.append(mapped[0])
            draw.line(mapped, fill=rgb, width=width)

        for layer, cx, cy, r in self.circles:
            _, rgb = LAYERS[layer]
            px, py = tx(cx, cy)
            rp = r * px_per_mm
            draw.ellipse((px - rp, py - rp, px + rp, py + rp), outline=rgb, width=2)

        try:
            font = ImageFont.truetype("arial.ttf", 14)
        except Exception:
            font = ImageFont.load_default()
        for lx, ly, text in self.labels:
            px, py = tx(lx, ly)
            draw.text((px, py), text, fill=(226, 232, 240), font=font)

        img.save(path)


VECTOR_FONT: dict[str, list[list[tuple[float, float]]]] = {
    "A": [[(0, 0), (0.5, 1), (1, 0)], [(0.2, 0.4), (0.8, 0.4)]],
    "D": [[(0, 0), (0, 1), (0.7, 1), (1, 0.7), (1, 0.3), (0.7, 0), (0, 0)]],
    "G": [[(1, 0.8), (0.7, 1), (0.25, 1), (0, 0.75), (0, 0.25), (0.25, 0), (0.8, 0), (1, 0.25), (1, 0.5), (0.55, 0.5)]],
    "I": [[(0.15, 1), (0.85, 1)], [(0.5, 1), (0.5, 0)], [(0.15, 0), (0.85, 0)]],
    "L": [[(0.1, 1), (0.1, 0), (0.95, 0)]],
    "O": [[(0.25, 0), (0, 0.25), (0, 0.75), (0.25, 1), (0.75, 1), (1, 0.75), (1, 0.25), (0.75, 0), (0.25, 0)]],
    "R": [[(0, 0), (0, 1), (0.75, 1), (1, 0.8), (1, 0.65), (0.75, 0.5), (0, 0.5)], [(0.45, 0.5), (1, 0)]],
    "S": [[(0.95, 0.85), (0.75, 1), (0.25, 1), (0.05, 0.8), (0.05, 0.6), (0.95, 0.4), (0.95, 0.2), (0.75, 0), (0.2, 0), (0.05, 0.18)]],
    "U": [[(0.05, 1), (0.05, 0.25), (0.25, 0), (0.75, 0), (0.95, 0.25), (0.95, 1)]],
    "W": [[(0, 1), (0.2, 0), (0.5, 0.55), (0.8, 0), (1, 1)]],
    "Z": [[(0, 1), (1, 1), (0, 0), (1, 0)]],
    "-": [[(0.15, 0.5), (0.85, 0.5)]],
    " ": [],
}


def draw_vector_text(
    dc: DrawingCollector, layer: str, text: str, cx: float, cy: float, char_h: float, char_w: float, gap: float
) -> None:
    total_w = len(text) * char_w + max(0, len(text) - 1) * gap
    x0 = cx - total_w / 2.0
    y0 = cy - char_h / 2.0
    for idx, ch in enumerate(text.upper()):
        strokes = VECTOR_FONT.get(ch, [])
        ox = x0 + idx * (char_w + gap)
        for st in strokes:
            dc.add_poly(layer, [(ox + px * char_w, y0 + py * char_h) for px, py in st], closed=False)


def finger_edge_points(
    p0: tuple[float, float],
    p1: tuple[float, float],
    depth: float,
    inset_start: float,
    inset_end: float,
    count: int,
    start_out: bool,
    kerf_comp: float = 0.0,
) -> list[tuple[float, float]]:
    dx, dy = p1[0] - p0[0], p1[1] - p0[1]
    L = math.hypot(dx, dy)
    ux, uy = dx / L, dy / L
    nx, ny = uy, -ux

    usable = L - inset_start - inset_end
    step = usable / count
    pts: list[tuple[float, float]] = [p0]

    for i in range(count):
        is_out = (i % 2 == 0) if start_out else (i % 2 == 1)
        s0 = inset_start + i * step
        s1 = inset_start + (i + 1) * step
        if is_out:
            s0 -= kerf_comp / 2.0
            s1 += kerf_comp / 2.0
            off = depth
        else:
            s0 += kerf_comp / 2.0
            s1 -= kerf_comp / 2.0
            off = 0.0
        pts.append((p0[0] + ux * s0 + nx * off, p0[1] + uy * s0 + ny * off))
        pts.append((p0[0] + ux * s1 + nx * off, p0[1] + uy * s1 + ny * off))

    pts.append(p1)
    return pts


def build_enclosure(
    out_dir: Path,
    thickness: float = 3.0,
    kerf: float = 0.12,
    usbc_x_from_left_wall: float = 27.0,
    usbc_height_above_pcb_top: float = 10.5,
) -> dict[str, Path]:
    out_dir.mkdir(parents=True, exist_ok=True)
    t = thickness
    k = kerf

    # Confirmed PCB dimensions from KiCad Board Statistics: 90.0 x 50.0 x 1.6 mm
    pcb_w = 90.0
    pcb_d = 50.0
    pcb_t = 1.6

    # OLED module dimensions requested: 2.7 x 2.4 cm = 27.0 x 24.0 mm
    oled_mod_w = 27.0
    oled_mod_h = 24.0

    # Internal cavity: +1.0 mm width clearance, +2.0 mm depth clearance, 44.0 mm vertical room
    w_in = 91.0
    d_in = 52.0
    h_in = 44.0

    w_ext = w_in + 2 * t   # 97.0 mm
    d_ext = d_in + 2 * t   # 58.0 mm
    h_wall = h_in + t      # 47.0 mm (full box with 3.0 mm lid = 50.0 mm)

    pad_h = 3.0
    pcb_bot_y = t + pad_h  # 6.0 mm from bottom exterior
    pcb_top_y = pcb_bot_y + pcb_t  # 7.6 mm from bottom exterior

    body = DrawingCollector()
    top_dc = DrawingCollector()
    all_dc = DrawingCollector()

    pos_front = (0.0, 0.0)
    pos_back = (108.0, 0.0)
    pos_left = (0.0, 62.0)
    pos_right = (72.0, 62.0)
    pos_bottom = (0.0, 124.0)
    pos_top = (108.0, 124.0)

    def place_poly(dc: DrawingCollector, ox: float, oy: float, layer: str, pts: list[tuple[float, float]], closed: bool):
        dc.add_poly(layer, [(ox + x, oy + y) for x, y in pts], closed=closed)

    tab_w = 14.0  # Lid alignment tab width (fits comfortably on 58 mm side walls)

    def build_fb_wall(ox: float, oy: float, label: str, is_front: bool) -> None:
        pts: list[tuple[float, float]] = []
        pts.extend(finger_edge_points((t, t), (w_ext - t, t), t, 0.0, 0.0, 7, start_out=False, kerf_comp=k))
        pts.extend(finger_edge_points((w_ext - t, t), (w_ext - t, h_wall), t, 0.0, 0.0, 5, start_out=True, kerf_comp=k)[1:])
        cx = w_ext / 2.0
        pts.extend([
            (cx + tab_w / 2.0 + k / 2.0, h_wall),
            (cx + tab_w / 2.0 + k / 2.0, h_wall + t),
            (cx - tab_w / 2.0 - k / 2.0, h_wall + t),
            (cx - tab_w / 2.0 - k / 2.0, h_wall),
        ])
        pts.extend(finger_edge_points((t, h_wall), (t, t), t, 0.0, 0.0, 5, start_out=True, kerf_comp=k)[1:-1])

        place_poly(body, ox, oy, "CUT", pts, True)
        place_poly(all_dc, ox, oy, "CUT", pts, True)
        body.add_label(ox + 2.0, oy - 6.0, label)
        all_dc.add_label(ox + 2.0, oy - 6.0, label)

        if is_front:
            # Front OLED viewing window for 27.0 x 24.0 mm module
            oled_cx = 27.0
            oled_cy = 30.0
            for dc in (body, all_dc):
                dc.add_round_rect("CUT", ox + oled_cx, oy + oled_cy, 23.6, 13.0, 1.5)
                # Engraved inside alignment box matching 2.7 x 2.4 cm OLED PCB
                dc.add_rect(
                    "ENGRAVE",
                    ox + oled_cx - oled_mod_w / 2.0,
                    oy + oled_cy - oled_mod_h / 2.0,
                    oled_mod_w,
                    oled_mod_h,
                )
                # Buzzer acoustic slots (4x vertical slots on right half)
                for si in range(4):
                    dc.add_round_rect("CUT", ox + 63.0 + si * 5.2, oy + 29.0, 2.4, 18.0, 1.2)
                draw_vector_text(dc, "ENGRAVE", "DRILLGUARD", ox + oled_cx, oy + 11.5, 2.8, 1.8, 0.5)
        else:
            # Back panel: standard USB-C cutout + 5x ventilation slots
            usbc_cy = pcb_top_y + usbc_height_above_pcb_top
            for dc in (body, all_dc):
                dc.add_round_rect("CUT", ox + usbc_x_from_left_wall, oy + usbc_cy, 15.0, 9.5, 3.0)
                for si in range(5):
                    dc.add_round_rect("CUT", ox + 57.0 + si * 5.5, oy + 28.0, 2.5, 18.0, 1.25)

    def build_lr_wall(ox: float, oy: float, label: str, is_left: bool) -> None:
        pts: list[tuple[float, float]] = []
        pts.extend(finger_edge_points((t, t), (d_ext - t, t), t, 0.0, 0.0, 5, start_out=False, kerf_comp=k))
        pts.extend(finger_edge_points((d_ext - t, t), (d_ext - t, h_wall), t, 0.0, 0.0, 5, start_out=False, kerf_comp=k)[1:])
        cx = d_ext / 2.0
        pts.extend([
            (cx + tab_w / 2.0 + k / 2.0, h_wall),
            (cx + tab_w / 2.0 + k / 2.0, h_wall + t),
            (cx - tab_w / 2.0 - k / 2.0, h_wall + t),
            (cx - tab_w / 2.0 - k / 2.0, h_wall),
        ])
        pts.extend(finger_edge_points((t, h_wall), (t, t), t, 0.0, 0.0, 5, start_out=False, kerf_comp=k)[1:-1])

        place_poly(body, ox, oy, "CUT", pts, True)
        place_poly(all_dc, ox, oy, "CUT", pts, True)
        body.add_label(ox + 2.0, oy - 6.0, label)
        all_dc.add_label(ox + 2.0, oy - 6.0, label)

        for dc in (body, all_dc):
            # Sliding keeper tab slot (10.2 x 3.2 mm) right above PCB top
            dc.add_round_rect("CUT", ox + d_ext / 2.0, oy + pcb_top_y + 1.65, 10.2, 3.2, 0.4)
            if is_left:
                # ACS712 3-wire cable slot (18 x 8.5 mm, >= 17 mm side margin)
                dc.add_round_rect("CUT", ox + d_ext / 2.0, oy + 27.0, 18.0, 8.5, 4.25)
            else:
                # Right: 2x sensor slots (14 x 8.5 mm) with 8.0 mm solid bridges
                dc.add_round_rect("CUT", ox + 18.0, oy + 27.0, 14.0, 8.5, 4.25)
                dc.add_round_rect("CUT", ox + 40.0, oy + 27.0, 14.0, 8.5, 4.25)

    def build_bottom(ox: float, oy: float) -> None:
        pts: list[tuple[float, float]] = [(0.0, 0.0)]
        pts.extend(finger_edge_points((t, t), (w_ext - t, t), t, 0.0, 0.0, 7, start_out=True, kerf_comp=k)[1:-1])
        pts.append((w_ext, 0.0))
        pts.extend(finger_edge_points((w_ext - t, t), (w_ext - t, d_ext - t), t, 0.0, 0.0, 5, start_out=True, kerf_comp=k)[1:-1])
        pts.append((w_ext, d_ext))
        pts.extend(finger_edge_points((w_ext - t, d_ext - t), (t, d_ext - t), t, 0.0, 0.0, 7, start_out=True, kerf_comp=k)[1:-1])
        pts.append((0.0, d_ext))
        pts.extend(finger_edge_points((t, d_ext - t), (t, t), t, 0.0, 0.0, 5, start_out=True, kerf_comp=k)[1:-1])

        place_poly(body, ox, oy, "CUT", pts, True)
        place_poly(all_dc, ox, oy, "CUT", pts, True)
        body.add_label(ox + 2.0, oy - 6.0, "BOTTOM (97x58mm)")
        all_dc.add_label(ox + 2.0, oy - 6.0, "BOTTOM (97x58mm)")

        for dc in (body, all_dc):
            for cx, cy in [
                (t, t),
                (w_ext - t - 8.0, t),
                (t, d_ext - t - 8.0),
                (w_ext - t - 8.0, d_ext - t - 8.0),
            ]:
                dc.add_rect("ENGRAVE", ox + cx, oy + cy, 8.0, 8.0)
            dc.add_rect("GUIDE", ox + t + 0.5, oy + t + 1.0, pcb_w, pcb_d)

    def build_top(ox: float, oy: float) -> None:
        tw = tab_w + 0.3
        pts: list[tuple[float, float]] = [
            (0.0, 0.0),
            (w_ext / 2.0 - tw / 2.0, 0.0),
            (w_ext / 2.0 - tw / 2.0, t + 0.15),
            (w_ext / 2.0 + tw / 2.0, t + 0.15),
            (w_ext / 2.0 + tw / 2.0, 0.0),
            (w_ext, 0.0),
            (w_ext, d_ext / 2.0 - tw / 2.0),
            (w_ext - (t + 0.15), d_ext / 2.0 - tw / 2.0),
            (w_ext - (t + 0.15), d_ext / 2.0 + tw / 2.0),
            (w_ext, d_ext / 2.0 + tw / 2.0),
            (w_ext, d_ext),
            (w_ext / 2.0 + tw / 2.0, d_ext),
            (w_ext / 2.0 + tw / 2.0, d_ext - (t + 0.15)),
            (w_ext / 2.0 - tw / 2.0, d_ext - (t + 0.15)),
            (w_ext / 2.0 - tw / 2.0, d_ext),
            (0.0, d_ext),
            (0.0, d_ext / 2.0 + tw / 2.0),
            (t + 0.15, d_ext / 2.0 + tw / 2.0),
            (t + 0.15, d_ext / 2.0 - tw / 2.0),
            (0.0, d_ext / 2.0 - tw / 2.0),
        ]

        for dc in (top_dc, all_dc):
            place_poly(dc, ox, oy, "CUT", pts, True)
            draw_vector_text(dc, "ENGRAVE", "Z-WARRIORS", ox + w_ext / 2.0, oy + d_ext / 2.0 + 4.0, 6.5, 4.4, 1.3)
            draw_vector_text(dc, "ENGRAVE", "DRILLGUARD", ox + w_ext / 2.0, oy + d_ext / 2.0 - 6.0, 3.4, 2.3, 0.7)
            m = 8.0
            c = 11.0
            for sx, sy, dx, dy in [
                (m, m, 1, 1),
                (w_ext - m, m, -1, 1),
                (w_ext - m, d_ext - m, -1, -1),
                (m, d_ext - m, 1, -1),
            ]:
                dc.add_poly("ENGRAVE", [
                    (ox + sx + dx * c, oy + sy),
                    (ox + sx + dx * 2.5, oy + sy),
                    (ox + sx, oy + sy + dy * 2.5),
                    (ox + sx, oy + sy + dy * c),
                ])

            # Through-cut LED viewing holes aligned to onboard 0603 SMD LEDs on 90x50mm PCB:
            # D1 (Green) at X_pcb=74.32, Y_pcb_from_top=37.96 -> X_top=77.82, Y_top=16.04 mm
            # D2 (Red)   at X_pcb=81.50, Y_pcb_from_top=37.95 -> X_top=85.00, Y_top=16.05 mm
            for led_x_pcb, led_y_pcb in [(74.32, 37.96), (81.50, 37.95)]:
                lx = ox + t + 0.5 + led_x_pcb
                ly = oy + t + 1.0 + (pcb_d - led_y_pcb)
                dc.add_circle("CUT", lx, ly, 2.0)  # 4.0 mm diameter viewing hole

        top_dc.add_label(ox + 2.0, oy - 6.0, "TOP (97x58mm)")
        all_dc.add_label(ox + 2.0, oy - 6.0, "TOP (97x58mm)")

    def build_small_parts(ox: float, oy: float) -> None:
        for i in range(8):
            px = ox + (i % 4) * 11.0
            py = oy + (i // 4) * 11.0
            for dc in (body, all_dc):
                dc.add_rect("CUT", px, py, 8.0, 8.0)
        body.add_label(ox, oy - 6.0, "8x CORNER PADS (8x8mm)")
        all_dc.add_label(ox, oy - 6.0, "8x CORNER PADS (8x8mm)")

        kx = ox + 52.0
        for i in range(2):
            ky = oy + i * 22.0
            # 9.8 mm wide neck fits 10.2x3.2 mm wall slot cleanly; 10 mm inward reach
            tab_pts = [
                (kx, ky + 3.0),
                (kx + 10.0, ky + 3.0),
                (kx + 10.0, ky + 12.8),
                (kx, ky + 12.8),
                (kx, ky + 15.8),
                (kx - 4.0, ky + 15.8),
                (kx - 4.0, ky),
                (kx, ky),
            ]
            for dc in (body, all_dc):
                dc.add_poly("CUT", tab_pts, closed=True)
        body.add_label(kx - 4.0, oy - 6.0, "2x KEEPER TABS")
        all_dc.add_label(kx - 4.0, oy - 6.0, "2x KEEPER TABS")

    build_fb_wall(*pos_front, "FRONT (97x50mm)", is_front=True)
    build_fb_wall(*pos_back, "BACK (97x50mm)", is_front=False)
    build_lr_wall(*pos_left, "LEFT (58x50mm)", is_left=True)
    build_lr_wall(*pos_right, "RIGHT (58x50mm)", is_left=False)
    build_bottom(*pos_bottom)
    build_top(*pos_top)
    build_small_parts(144.0, 66.0)

    for dc_name, dc in (("body", body), ("top", top_dc), ("all", all_dc)):
        stats = dc.audit_laser_ready()
        print(f"Audit [{dc_name}]: {stats}")

    p_body = out_dir / "DrillGuard_Body_3mm_Acrylic.dxf"
    p_top = out_dir / "DrillGuard_Top_3mm_Clear.dxf"
    p_all = out_dir / "DrillGuard_All_Sheets.dxf"
    p_fab = out_dir / "DrillGuard_Fab_CutOnly.dxf"
    p_svg = out_dir / "DrillGuard_Preview.svg"
    p_png = out_dir / "DrillGuard_Preview.png"

    body.export_dxf(p_body, cut_only=False, include_guide=False)
    top_dc.export_dxf(p_top, cut_only=False, include_guide=False)
    all_dc.export_dxf(p_all, cut_only=False, include_guide=False)
    all_dc.export_dxf(p_fab, cut_only=True, include_guide=False)
    all_dc.export_svg(p_svg)
    all_dc.export_png(p_png)

    return {
        "fab_cut_only_dxf": p_fab,
        "body_dxf": p_body,
        "top_dxf": p_top,
        "all_dxf": p_all,
        "preview_svg": p_svg,
        "preview_png": p_png,
    }


def main() -> None:
    parser = argparse.ArgumentParser(description="Generate DrillGuard laser-cutting DXF files.")
    parser.add_argument("--out-dir", type=Path, default=Path(r"D:\harware hacks\DrillGuard\enclosure"))
    parser.add_argument("--thickness", type=float, default=3.0)
    parser.add_argument("--kerf", type=float, default=0.12)
    parser.add_argument("--usbc-x", type=float, default=27.0)
    parser.add_argument("--usbc-height", type=float, default=10.5)
    args = parser.parse_args()
    outputs = build_enclosure(args.out_dir, args.thickness, args.kerf, args.usbc_x, args.usbc_height)
    for k, v in outputs.items():
        print(f"{k}: {v}")


if __name__ == "__main__":
    main()
