import html
import math
import os
import re
import sys

NONTERMINALS = set("SNEPMFW")
R = 14.0
GAP = 0.2 * R
FLOOR_H = 66.0                 # базовая высота слоя
COLLISION_RADIUS = R + 1.0      # радиус коллизии на 1 больше реального R

MAX_EDGE_SHIFTS = 20
FLOOR_HEIGHT_STEP = 5.0
MAX_LAYER_RESETS = 60


class Node:
    def __init__(self, label, pos="", parent=None, floor=0):
        self.label = label
        self.pos = pos
        self.parent = parent
        self.floor = floor
        self.children = []
        self.x = 0.0
        self.y = 0.0


def read_rules(filepath):
    if not os.path.exists(filepath):
        raise FileNotFoundError(f"Файл '{filepath}' не найден.")

    content = None
    for enc in ("utf-8", "cp1251"):
        try:
            with open(filepath, "r", encoding=enc) as f:
                content = f.read()
            break
        except UnicodeDecodeError:
            continue
    if content is None:
        raise ValueError(f"Не удалось прочитать '{filepath}'.")

    pattern = re.compile(r"^\s*(\d+)\s*:\s*([A-Z])\s*->\s*(\S+)\s*$")
    rules = []
    for line in content.splitlines():
        m = pattern.match(line)
        if m:
            rhs = m.group(3)
            if rhs.startswith(":"):
                rhs = rhs[1:]
            rules.append((m.group(1), m.group(2), rhs))

    if not rules:
        raise ValueError("Не найдены правила вида '0 : S->Il;S'.")
    return rules


def build_tree(rules):
    root = None
    stack = []

    for pos, lhs, rhs in rules:
        if root is None:
            root = Node(lhs, pos, parent=None)
            current = root
        else:
            current = stack.pop()
            current.pos = pos

        nt_children = []
        for ch in rhs:
            child = Node(ch, parent=current)
            current.children.append(child)
            if ch in NONTERMINALS:
                nt_children.append(child)

        for child in reversed(nt_children):
            stack.append(child)

    return root


def collect_floors(root):
    floors = []

    def dfs(node, floor):
        node.floor = floor
        while len(floors) <= floor:
            floors.append([])
        floors[floor].append(node)
        for child in node.children:
            dfs(child, floor + 1)

    dfs(root, 0)
    return floors


def init_floor_positions(floors):
    step = 2.0 * R + GAP
    for f_idx, row in enumerate(floors):
        y = f_idx * FLOOR_H
        for i, node in enumerate(row):
            node.x = i * step
            node.y = y


def dist_point_to_segment(px, py, x1, y1, x2, y2):
    dx = x2 - x1
    dy = y2 - y1
    seg_len_sq = dx * dx + dy * dy
    if seg_len_sq == 0.0:
        return math.hypot(px - x1, py - y1)
    t = ((px - x1) * dx + (py - y1) * dy) / seg_len_sq
    t = max(0.0, min(1.0, t))
    proj_x = x1 + t * dx
    proj_y = y1 + t * dy
    return math.hypot(px - proj_x, py - proj_y)


def edge_collides_two_layers(parent, child, floors, hit_limit):
    """Проверяем пересечение ребра только с кругами на родительском и дочернем слоях."""
    x1, y1 = parent.x, parent.y
    x2, y2 = child.x, child.y
    min_x = min(x1, x2) - hit_limit
    max_x = max(x1, x2) + hit_limit

    candidates = []
    if 0 <= parent.floor < len(floors):
        candidates.extend(floors[parent.floor])
    if 0 <= child.floor < len(floors) and child.floor != parent.floor:
        candidates.extend(floors[child.floor])

    max_need = 0.0
    for circle in candidates:
        if circle is parent or circle is child:
            continue
        if circle.x < min_x or circle.x > max_x:
            continue
        d = dist_point_to_segment(circle.x, circle.y, x1, y1, x2, y2)
        if d <= hit_limit:
            need = (hit_limit - d) + GAP
            if need > max_need:
                max_need = need
    return max_need


def shift_tail_from_node(row, start_idx, dx):
    step = 2.0 * R + GAP
    row[start_idx].x += dx
    for i in range(start_idx + 1, len(row)):
        min_x = row[i - 1].x + step
        if row[i].x < min_x:
            row[i].x = min_x
        else:
            row[i].x += dx


def resolve_layer_by_layer(floors, max_shifts_per_edge=MAX_EDGE_SHIFTS):
    step = 2.0 * R + GAP
    hit_limit = COLLISION_RADIUS
    locked = set()
    total_shifts = 0
    stuck_edges = 0

    base_xs = [[n.x for n in row] for row in floors]

    f_idx = 1
    layer_resets = {}
    entered_floors = set()

    while f_idx < len(floors):
        row = floors[f_idx]
        reset_happened = False

        if f_idx not in entered_floors:
            entered_floors.add(f_idx)
            base_y = f_idx * FLOOR_H
            prev_max_y = max((n.y for n in floors[f_idx - 1]), default=0.0)
            target_y = max(base_y, prev_max_y + FLOOR_H)
            for n in row:
                n.y = target_y

        for idx, child in enumerate(list(row)):
            cid = id(child)
            if cid in locked:
                continue

            parent = child.parent
            if parent is None:
                locked.add(cid)
                continue

            shifts = 0
            while shifts < max_shifts_per_edge:
                need = edge_collides_two_layers(parent, child, floors, hit_limit)
                if need <= 0.0:
                    break
                dx = max(step * 0.5, need)
                # Двигаем только child и правый хвост, левые круги не трогаем
                shift_tail_from_node(row, idx, dx)
                shifts += 1
                total_shifts += 1

            if edge_collides_two_layers(parent, child, floors, hit_limit) > 0.0:
                resets = layer_resets.get(f_idx, 0)
                if resets < MAX_LAYER_RESETS:
                    layer_resets[f_idx] = resets + 1

                    for n in row:
                        n.y += FLOOR_HEIGHT_STEP

                    for i, n in enumerate(row):
                        n.x = base_xs[f_idx][i]
                        locked.discard(id(n))

                    reset_happened = True
                    break
                else:
                    stuck_edges += 1
                    locked.add(cid)
            else:
                locked.add(cid)

        if not reset_happened:
            f_idx += 1

    return total_shifts, stuck_edges

def render_svg(floors, out_path="tree.svg"):
    all_nodes = [n for row in floors for n in row]
    min_x = min((n.x for n in all_nodes), default=0.0)
    min_y = min((n.y for n in all_nodes), default=0.0)
    for n in all_nodes:
        n.x -= min_x
        n.y -= min_y

    max_x = max((n.x for n in all_nodes), default=0.0)
    max_y = max((n.y for n in all_nodes), default=0.0)

    margin = 24.0
    ox = margin + R
    oy = margin + R
    width = max_x + 2.0 * (margin + R)
    height = max_y + 2.0 * (margin + R)

    svg = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width:.1f}" height="{height:.1f}" '
        f'viewBox="0 0 {width:.1f} {height:.1f}">',
        '  <g fill="none" stroke="#000000" stroke-width="1.0">',
    ]

    for node in all_nodes:
        if node.parent is None:
            continue
        x1, y1 = node.parent.x + ox, node.parent.y + oy
        x2, y2 = node.x + ox, node.y + oy
        dist = math.hypot(x2 - x1, y2 - y1)
        if dist <= 2.0 * R:
            continue
        ux, uy = (x2 - x1) / dist, (y2 - y1) / dist
        svg.append(
            f'    <line x1="{x1 + ux * R:.2f}" y1="{y1 + uy * R:.2f}" '
            f'x2="{x2 - ux * R:.2f}" y2="{y2 - uy * R:.2f}"/>'
        )

    for node in all_nodes:
        cx, cy = node.x + ox, node.y + oy
        svg.append(f'    <circle cx="{cx:.2f}" cy="{cy:.2f}" r="{R:.1f}"/>')

    svg.append("  </g>")

    svg.append(
        '  <g font-family="Times New Roman, Times, serif" font-size="12" '
        'text-anchor="middle" dominant-baseline="central" fill="#000000" stroke="none">'
    )
    for node in all_nodes:
        cx, cy = node.x + ox, node.y + oy
        svg.append(f'    <text x="{cx:.2f}" y="{cy:.2f}">{html.escape(node.label)}</text>')
    svg.append("  </g>")
    svg.append("</svg>")

    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(svg))


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "tree.txt"
    rules = read_rules(path)
    root = build_tree(rules)
    floors = collect_floors(root)
    init_floor_positions(floors)
    shifts, stuck = resolve_layer_by_layer(floors)
    render_svg(floors, "tree.svg")
    total_nodes = sum(len(r) for r in floors)
    print(
        f"Готово: tree.svg | этажей={len(floors)}, узлов={total_nodes}, "
        f"сдвигов={shifts}, упёрлось_в_лимит={stuck}"
    )


if __name__ == "__main__":
    main()