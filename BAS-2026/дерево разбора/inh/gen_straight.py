import html
import math
import os
import re
import sys

NONTERMINALS = set("SNEPMFW")
R = 14.0
GAP = 0.2 * R
FLOOR_H = 50.0                  # базовая высота слоя
COLLISION_RADIUS = R + 2.0      # радиус коллизии на 2 больше реального R

MAX_EDGE_SHIFTS = 30
FLOOR_HEIGHT_STEP = 5.0
MAX_LAYER_RESETS = 60

# Логический сдвиг корня до расчёта коллизий и рёбер
ROOT_EXTRA_X = 500.0
ROOT_EXTRA_Y = 0.0
ROOT_CENTER_ON_CHILDREN = False  # True — дополнительно центрировать корень над его детьми

# Параметры разбиения на листы (по количеству узлов)
MAX_NODES_PER_PAGE = 120
MIN_TAIL_NODES = 60


class Node:
    def __init__(self, label, pos="", parent=None, floor=0):
        self.label = label
        self.pos = pos
        self.parent = parent
        self.floor = floor
        self.children = []
        self.x = 0.0
        self.y = 0.0
        self.is_stub = False
        self.link_note = ""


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


def count_nodes(node):
    return 1 + sum(count_nodes(c) for c in node.children)


def split_into_pages(root):
    pages = []
    queue = [(root, None, "")]
    page_map = {id(root): 1}

    while queue:
        subroot, from_page, from_pos = queue.pop(0)
        subroot.parent = None
        p_idx = page_map[id(subroot)]
        if from_page is not None:
            subroot.link_note = f"<<< Лист {from_page} (Поз. {from_pos})"

        outgoing = []
        total_now = count_nodes(subroot)

        if total_now > MAX_NODES_PER_PAGE:
            candidates = []

            def collect_candidates(node):
                for idx in range(len(node.children) - 1, -1, -1):
                    child = node.children[idx]
                    if child.label in ("S", "N") and child.children:
                        child_size = count_nodes(child)
                        kept_size = total_now - child_size
                        if child_size >= MIN_TAIL_NODES and kept_size >= 1:
                            fits = 1 if kept_size <= MAX_NODES_PER_PAGE else 0
                            candidates.append(
                                (fits, -abs(MAX_NODES_PER_PAGE - kept_size), child_size, node, idx, child)
                            )
                    collect_candidates(child)

            collect_candidates(subroot)

            if candidates:
                candidates.sort(key=lambda x: (x[0], x[1], x[2]), reverse=True)
                _, _, _, parent_node, child_idx, child = candidates[0]

                next_p = len(page_map) + 1
                page_map[id(child)] = next_p

                stub = Node(child.label, child.pos, parent=parent_node)
                stub.is_stub = True
                stub.link_note = f">>> Лист {next_p} (Поз. {child.pos})"
                parent_node.children[child_idx] = stub

                outgoing.append((next_p, child.pos))
                queue.append((child, p_idx, child.pos))

        pages.append((p_idx, subroot, outgoing))

    pages.sort(key=lambda item: item[0])
    return pages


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


def apply_root_offset(floors):
    if not floors or not floors[0]:
        return 0.0
    root = floors[0][0]
    if ROOT_CENTER_ON_CHILDREN and root.children:
        mid_x = 0.5 * (root.children[0].x + root.children[-1].x)
        root.x = mid_x + ROOT_EXTRA_X
    else:
        root.x += ROOT_EXTRA_X
    root.y += ROOT_EXTRA_Y

    min_x = min((n.x for row in floors for n in row), default=0.0)
    if min_x < 0.0:
        shift = -min_x
        for row in floors:
            for n in row:
                n.x += shift
        return shift
    return 0.0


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


def resolve_layer_by_layer(floors, root_shift_x=0.0, max_shifts_per_edge=MAX_EDGE_SHIFTS):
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

        # Для 1-го слоя не копируем ROOT_EXTRA_X, чтобы сдвиг корня реально влиял на ветки
        if f_idx == 1:
            anchor_x = root_shift_x
        else:
            anchor_x = floors[f_idx - 1][0].x if floors[f_idx - 1] else 0.0

        if f_idx not in entered_floors:
            entered_floors.add(f_idx)
            base_y = f_idx * FLOOR_H
            prev_max_y = max((n.y for n in floors[f_idx - 1]), default=0.0)
            target_y = max(base_y, prev_max_y + FLOOR_H)
            for i, n in enumerate(row):
                n.x = anchor_x + base_xs[f_idx][i]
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
                        n.x = anchor_x + base_xs[f_idx][i]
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


def render_page_svg(floors, out_path):
    all_nodes = [n for row in floors for n in row]
    min_x = min((n.x for n in all_nodes), default=0.0)
    min_y = min((n.y for n in all_nodes), default=0.0)
    for n in all_nodes:
        n.x -= min_x
        n.y -= min_y

    max_x = max((n.x for n in all_nodes), default=0.0)
    max_y = max((n.y for n in all_nodes), default=0.0)

    margin_x = 120.0
    margin_y = 48.0
    ox = margin_x + R
    oy = margin_y + R
    width = max_x + 2.0 * (margin_x + R)
    height = max_y + 2.0 * (margin_y + R)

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
        if node.is_stub:
            svg.append(f'    <circle cx="{cx:.2f}" cy="{cy:.2f}" r="{R + 3.0:.1f}" stroke-width="1.2"/>')
        svg.append(f'    <circle cx="{cx:.2f}" cy="{cy:.2f}" r="{R:.1f}"/>')

    svg.append("  </g>")

    svg.append(
        '  <g font-family="Times New Roman, Times, serif" font-size="12" '
        'text-anchor="middle" dominant-baseline="central" fill="#000000" stroke="none">'
    )
    for node in all_nodes:
        cx, cy = node.x + ox, node.y + oy
        svg.append(f'    <text x="{cx:.2f}" y="{cy:.2f}">{html.escape(node.label)}</text>')
        if node.link_note:
            note_y = cy - R - 18.0 if not node.is_stub else cy + R + 18.0
            svg.append(
                f'    <text x="{cx:.2f}" y="{note_y:.2f}" font-size="10" font-weight="bold">'
                f'{html.escape(node.link_note)}</text>'
            )
    svg.append("  </g>")
    svg.append("</svg>")

    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(svg))


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else "tree.txt"
    rules = read_rules(path)
    root = build_tree(rules)

    pages = split_into_pages(root)
    for p_num, page_root, outgoing in pages:
        floors = collect_floors(page_root)
        init_floor_positions(floors)
        root_shift_x = apply_root_offset(floors)
        shifts, stuck = resolve_layer_by_layer(floors, root_shift_x=root_shift_x)
        out_path = f"tree_page_{p_num}.svg"
        render_page_svg(floors, out_path)
        link = f" -> лист {outgoing[0][0]}" if outgoing else " (конец)"
        print(
            f"Создан {out_path} | узлов={count_nodes(page_root)} | этажей={len(floors)} | "
            f"сдвигов={shifts} | лимит={stuck}{link}"
        )


if __name__ == "__main__":
    main()