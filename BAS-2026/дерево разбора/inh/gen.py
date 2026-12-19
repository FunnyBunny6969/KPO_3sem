import os
import re
import sys
import html

NONTERMINALS = set("SNEPMFW")
DX = 16.0
R = 7.0
# TARGET_LEAVES = 75
# MIN_KEPT = 45
# MIN_TAIL = 25

TARGET_LEAVES = 95
MIN_KEPT = 45
MIN_TAIL = 45


MAX_PAGE_W = 1120.0   # максимальная ширина листа (px), например A4/альбом
MAX_PAGE_H = 790.0    # максимальная высота листа (px)


def clone_subtree(node, parent=None):
    """Глубокая копия поддерева, чтобы не портить исходные ссылки."""
    copy = Node(node.label, node.pos, parent=parent)
    for ch in node.children:
        copy.children.append(clone_subtree(ch, parent=copy))
    return copy


def count_subtree(node):
    return 1 + sum(count_subtree(ch) for ch in node.children)


def measure_layout(root):
    """Возвращает (floors, width, height) для текущего дерева."""
    floors = collect_floors(root)
    init_floor_positions(floors)
    resolve_layer_by_layer(floors)

    all_nodes = [n for row in floors for n in row]
    min_x = min((n.x for n in all_nodes), default=0.0)
    min_y = min((n.y for n in all_nodes), default=0.0)
    max_x = max((n.x for n in all_nodes), default=0.0)
    max_y = max((n.y for n in all_nodes), default=0.0)

    margin = 24.0
    width = (max_x - min_x) + 2.0 * (margin + R)
    height = (max_y - min_y) + 2.0 * (margin + R)
    return floors, width, height


def find_single_cut_node(root, floors, max_h):
    """
    Выбирает 1 узел с потомками для переноса на следующий лист.
    Приоритет: узлы на границе допустимой высоты с наибольшим поддеревом.
    """
    candidates = []
    for row in floors:
        for node in row:
            if node is root:
                continue
            if not node.children:
                continue
            # Кандидат должен помещаться на текущем листе по высоте
            if node.y + 2.0 * R <= max_h:
                candidates.append((node.floor, count_subtree(node), node))

    if not candidates:
        # Если даже первый этаж слишком высокий — берём самого тяжелого ребёнка корня
        heavy = [ch for ch in root.children if ch.children]
        if heavy:
            return max(heavy, key=count_subtree)
        return None

    # Берём узел с самым большим поддеревом (при равенстве — ниже по этажу)
    candidates.sort(key=lambda item: (item[1], item[0]), reverse=True)
    return candidates[0][2]


def split_tree_into_pages(root, max_w=MAX_PAGE_W, max_h=MAX_PAGE_H, out_prefix="tree_page"):
    """
    Режет дерево на последовательность листов: на каждом листе ровно 1 переход дальше.
    Сохраняет tree_page_1.svg, tree_page_2.svg, ...
    """
    curr_root = clone_subtree(root)
    page_num = 1
    results = []

    while True:
        floors, w, h = measure_layout(curr_root)

        if w <= max_w and h <= max_h:
            out_path = f"{out_prefix}_{page_num}.svg"
            render_svg(floors, out_path)
            results.append((page_num, out_path, w, h, None))
            break

        cut_node = find_single_cut_node(curr_root, floors, max_h)
        if cut_node is None:
            # Резать больше нечего — сохраняем как есть
            out_path = f"{out_prefix}_{page_num}.svg"
            render_svg(floors, out_path)
            results.append((page_num, out_path, w, h, None))
            break

        # Копия для следующего листа (начиная с cut_node)
        next_root = clone_subtree(cut_node, parent=None)
        next_page = page_num + 1

        # На текущем листе оставляем cut_node как переход на следующий лист
        cut_node.children = []
        cut_node.label = f"{cut_node.label}→{next_page}"

        # Пересчитываем текущий лист уже без отрезанного поддерева и сохраняем
        page_floors, pw, ph = measure_layout(curr_root)
        out_path = f"{out_prefix}_{page_num}.svg"
        render_svg(page_floors, out_path)
        results.append((page_num, out_path, pw, ph, next_page))

        curr_root = next_root
        page_num = next_page

    return results


class Node:
    def __init__(self, label, pos=""):
        self.label = label
        self.pos = pos
        self.children = []
        self.link_note = ""
        self.is_stub = False
        self.x = 0.0
        self.y = 0.0


def read_rules_from_file(filepath):
    if not os.path.exists(filepath):
        raise FileNotFoundError(
            f"Файл '{filepath}' не найден. Положи дерево разбора в '{filepath}' "
            f"или передай путь аргументом: py gen.py путь_к_файлу.txt"
        )

    content = None
    for enc in ("utf-8", "cp1251"):
        try:
            with open(filepath, "r", encoding=enc) as f:
                content = f.read()
            break
        except UnicodeDecodeError:
            continue

    if content is None:
        raise ValueError(f"Не удалось прочитать файл '{filepath}' ни в UTF-8, ни в Windows-1251.")

    # Поддерживает как чистый файл с деревом, так и полный .log транслятора
    pattern = re.compile(r"^\s*(\d+)\s*:\s*([A-Z])\s*->\s*(\S+)\s*$")
    parsed_lines = []
    for line in content.splitlines():
        m = pattern.match(line)
        if m:
            parsed_lines.append((m.group(1), m.group(2), m.group(3)))

    if not parsed_lines:
        raise ValueError(f"В файле '{filepath}' не найдены строки вида '0 : S->Il;S'.")

    return parsed_lines


def build_tree(parsed_lines):
    root = None
    stack = []

    for pos_str, lhs, rhs in parsed_lines:
        if root is None:
            root = Node(lhs, pos_str)
            current = root
        else:
            current = stack.pop()
            current.pos = pos_str

        nt_children = []
        for ch in rhs:
            child = Node(ch)
            current.children.append(child)
            if ch in NONTERMINALS:
                nt_children.append(child)

        for child in reversed(nt_children):
            stack.append(child)

    return root


def count_leaves(node):
    if not node.children:
        return 1
    return sum(count_leaves(c) for c in node.children)


def split_into_pages(root):
    pages = []
    queue = [(root, None, "")]
    page_map = {id(root): 1}

    def extract_page(subroot, from_page, from_pos):
        p_idx = page_map[id(subroot)]
        if from_page is not None:
            subroot.link_note = f"<<< Лист {from_page} (Поз. {from_pos})"

        outgoing = []

        def walk(node):
            if not node.children:
                return

            for idx in range(len(node.children) - 1, -1, -1):
                child = node.children[idx]
                if child.label in ("S", "N") and child.children:
                    total_now = count_leaves(subroot)
                    child_size = count_leaves(child)
                    kept_size = total_now - child_size

                    if total_now > TARGET_LEAVES and kept_size >= MIN_KEPT and child_size >= MIN_TAIL:
                        next_p = len(page_map) + 1
                        page_map[id(child)] = next_p

                        stub = Node(child.label, child.pos)
                        stub.is_stub = True
                        stub.link_note = f">>> Лист {next_p} (Поз. {child.pos})"
                        node.children[idx] = stub

                        outgoing.append((next_p, child.pos))
                        queue.append((child, p_idx, child.pos))

            for c in node.children:
                walk(c)

        walk(subroot)
        pages.append((p_idx, subroot, outgoing))

    while queue:
        node_item, f_page, f_pos = queue.pop(0)
        extract_page(node_item, f_page, f_pos)

    pages.sort(key=lambda item: item[0])
    return pages


def collect_geometry(page_root):
    nodes = []
    segments = []

    def traverse(node):
        nodes.append(node)
        n = len(node.children)
        if n == 0:
            return

        corridor_top = node.y + R + 3.0
        corridor_bot = node.children[0].y - R - 3.0
        avail_h = max(4.0, corridor_bot - corridor_top)

        center = (n - 1) / 2.0
        edges_info = []
        for idx, c in enumerate(node.children):
            spread = ((idx - center) / max(1.0, n)) * (R * 1.1)
            sx = node.x + spread
            ex = c.x
            edges_info.append((abs(ex - sx), idx, sx, ex, c))

        max_dx = max((item[0] for item in edges_info), default=1.0)
        if max_dx < 1.0:
            max_dx = 1.0

        for dist_x, idx, sx, ex, c in edges_info:
            ratio = 1.0 - (dist_x / max_dx)
            track_y = corridor_top + 1.5 + ratio * (avail_h - 3.0)

            sy = node.y + R - 0.5
            ey = c.y - R
            dx = ex - sx

            if abs(dx) < 0.5:
                pts = [(sx, sy), (ex, ey)]
            else:
                sign = 1.0 if dx > 0 else -1.0
                diag = min(abs(dx) / 2.0, 4.5)
                y_bend1 = max(sy + 1.0, track_y - diag)
                y_bend2 = track_y
                y_bend3 = min(ey - 1.0, track_y + diag)
                pts = [
                    (sx, sy),
                    (sx, y_bend1),
                    (sx + sign * diag, y_bend2),
                    (ex - sign * diag, y_bend2),
                    (ex, y_bend3),
                    (ex, ey),
                ]
            for i in range(len(pts) - 1):
                segments.append((pts[i][0], pts[i][1], pts[i + 1][0], pts[i + 1][1]))
            traverse(c)

    traverse(page_root)
    return nodes, segments


def rects_overlap(ax1, ay1, ax2, ay2, bx1, by1, bx2, by2):
    return not (ax2 < bx1 or ax1 > bx2 or ay2 < by1 or ay1 > by2)


def segment_hits_rect(x1, y1, x2, y2, rx1, ry1, rx2, ry2):
    # Проверяем ограничивающий прямоугольник отрезка + несколько промежуточных точек
    if not rects_overlap(min(x1, x2), min(y1, y2), max(x1, x2), max(y1, y2), rx1, ry1, rx2, ry2):
        return False
    for t in (0.0, 0.25, 0.5, 0.75, 1.0):
        px = x1 + (x2 - x1) * t
        py = y1 + (y2 - y1) * t
        if rx1 <= px <= rx2 and ry1 <= py <= ry2:
            return True
    return False


def choose_label_placement(node, all_nodes, all_segments, placed_boxes, min_x, max_x, min_y, max_y):
    text = node.link_note
    text_w = len(text) * 4.5 + 4.0
    text_h = 10.5
    r_eff = R + (2.0 if node.is_stub else 0.0)

    # 4 кандидата: снизу, справа, слева, сверху
    candidates = [
        (
            "bottom",
            node.x,
            node.y + r_eff + 18.0,
            "middle",
            node.x - text_w / 2.0,
            node.y + r_eff + 12.0,
            node.x + text_w / 2.0,
            node.y + r_eff + 12.0 + text_h,
            (node.x, node.y + r_eff, node.x, node.y + r_eff + 11.0),
        ),
        (
            "right",
            node.x + r_eff + 11.0,
            node.y,
            "start",
            node.x + r_eff + 10.0,
            node.y - text_h / 2.0,
            node.x + r_eff + 10.0 + text_w,
            node.y + text_h / 2.0,
            (node.x + r_eff, node.y, node.x + r_eff + 9.0, node.y),
        ),
        (
            "left",
            node.x - r_eff - 11.0,
            node.y,
            "end",
            node.x - r_eff - 10.0 - text_w,
            node.y - text_h / 2.0,
            node.x - r_eff - 10.0,
            node.y + text_h / 2.0,
            (node.x - r_eff, node.y, node.x - r_eff - 9.0, node.y),
        ),
        (
            "top",
            node.x,
            node.y - r_eff - 16.0,
            "middle",
            node.x - text_w / 2.0,
            node.y - r_eff - 11.0 - text_h,
            node.x + text_w / 2.0,
            node.y - r_eff - 11.0,
            (node.x, node.y - r_eff, node.x, node.y - r_eff - 10.0),
        ),
    ]

    # Приоритет по умолчанию: для корня листа удобнее верх/право, для точки разрыва — низ/право/лево
    base_bias = {"top": 0, "right": 1, "left": 2, "bottom": 3} if not node.is_stub else {"bottom": 0, "right": 1, "left": 2, "top": 3}

    best = None
    best_score = 10**9

    for direction, tx, ty, anchor, bx1, by1, bx2, by2, leader in candidates:
        penalty = base_bias[direction]

        # Штраф за выход за пределы холста или наезд на заголовок сверху
        if bx1 < min_x or bx2 > max_x or by1 < min_y or by2 > max_y:
            penalty += 500

        # Штраф за пересечение с другими узлами
        for other in all_nodes:
            if other is node:
                continue
            orad = R + (2.0 if other.is_stub else 0.0) + 2.0
            if rects_overlap(bx1, by1, bx2, by2, other.x - orad, other.y - orad, other.x + orad, other.y + orad):
                penalty += 1000

        # Штраф за пересечение с линиями связей
        for sx1, sy1, sx2, sy2 in all_segments:
            if segment_hits_rect(sx1, sy1, sx2, sy2, bx1, by1, bx2, by2):
                penalty += 300

        # Штраф за наезд на уже размещённые надписи
        for pbx1, pby1, pbx2, pby2 in placed_boxes:
            if rects_overlap(bx1, by1, bx2, by2, pbx1, pby1, pbx2, pby2):
                penalty += 800

        if penalty < best_score:
            best_score = penalty
            best = (tx, ty, anchor, bx1, by1, bx2, by2, leader)

    placed_boxes.append((best[3], best[4], best[5], best[6]))
    return best


def render_pages(pages):
    total_pages = len(pages)

    for p_num, page_root, outgoing in pages:
        max_children_at_depth = {}

        def scan_depths(node, depth=0):
            cnt = len(node.children)
            if cnt > max_children_at_depth.get(depth, 0):
                max_children_at_depth[depth] = cnt
            for c in node.children:
                scan_depths(c, depth + 1)

        scan_depths(page_root)

        level_y = {0: 55.0}
        max_d = max(max_children_at_depth.keys(), default=0)
        for d in range(max_d + 1):
            step = max(34.0, 22.0 + max_children_at_depth.get(d, 0) * 3.2)
            level_y[d + 1] = level_y[d] + step

        leaf_x = 0.0
        max_y = 0.0

        def layout(node, depth=0):
            nonlocal leaf_x, max_y
            node.y = level_y[depth]
            if node.y > max_y:
                max_y = node.y

            if not node.children:
                node.x = leaf_x + 55.0
                leaf_x += DX
            else:
                for c in node.children:
                    layout(c, depth + 1)
                node.x = (node.children[0].x + node.children[-1].x) / 2.0

        layout(page_root)

        width = int(leaf_x + 165)
        height = int(max_y + 55)

        all_nodes, all_segments = collect_geometry(page_root)
        placed_boxes = []
        placements = {}

        for n in all_nodes:
            if n.link_note:
                placements[id(n)] = choose_label_placement(
                    n, all_nodes, all_segments, placed_boxes,
                    min_x=10.0, max_x=width - 10.0, min_y=28.0, max_y=height - 8.0
                )

        # Если какая-то надпись вылезла за границы холста, автоматически расширяем viewBox
        extra_left = 0.0
        extra_right = 0.0
        extra_bottom = 0.0
        for tx, ty, anchor, bx1, by1, bx2, by2, leader in placements.values():
            if bx1 < 10.0:
                extra_left = max(extra_left, 15.0 - bx1)
            if bx2 > width - 10.0:
                extra_right = max(extra_right, bx2 - (width - 15.0))
            if by2 > height - 8.0:
                extra_bottom = max(extra_bottom, by2 - (height - 12.0))

        final_w = int(width + extra_left + extra_right)
        final_h = int(height + extra_bottom)

        svg = []
        ns = "http://www.w3.org/2000/svg"
        svg.append(f'<svg xmlns="{ns}" width="{final_w}" height="{final_h}" viewBox="0 0 {final_w} {final_h}">')
        svg.append('<rect width="100%" height="100%" fill="white"/>')



        # header_info = f"{p_num} из {total_pages}"
        # if len(outgoing) > 1:
        #     links_str = ", ".join(f"Лист {lp} (Поз. {pos})" for lp, pos in outgoing)
        #     header_info += f" | Переходы ({len(outgoing)}): {links_str}"
        # elif len(outgoing) == 1:
        #     header_info += f" | Переход: Лист {outgoing[0][0]} (Поз. {outgoing[0][1]})"
        # svg.append(f'<text x="15" y="20" font-family="Times New Roman, serif" font-size="14" font-weight="bold">{html.escape(header_info)}</text>')
        
        svg.append(f'<g transform="translate({extra_left:.1f}, 0)">')
        svg.append('<g fill="none" stroke="black" stroke-width="0.7">')

        def draw_pcb_edges(node):
            n = len(node.children)
            if n == 0:
                return
            corridor_top = node.y + R + 3.0
            corridor_bot = node.children[0].y - R - 3.0
            avail_h = max(4.0, corridor_bot - corridor_top)

            center = (n - 1) / 2.0
            edges_info = []
            for idx, c in enumerate(node.children):
                spread = ((idx - center) / max(1.0, n)) * (R * 1.1)
                sx = node.x + spread
                ex = c.x
                edges_info.append((abs(ex - sx), idx, sx, ex, c))

            max_dx = max((item[0] for item in edges_info), default=1.0)
            if max_dx < 1.0:
                max_dx = 1.0

            for dist_x, idx, sx, ex, c in edges_info:
                ratio = 1.0 - (dist_x / max_dx)
                track_y = corridor_top + 1.5 + ratio * (avail_h - 3.0)

                sy = node.y + R - 0.5
                ey = c.y - R
                dx = ex - sx

                if abs(dx) < 0.5:
                    svg.append(f'<line x1="{sx:.1f}" y1="{sy:.1f}" x2="{ex:.1f}" y2="{ey:.1f}"/>')
                else:
                    sign = 1.0 if dx > 0 else -1.0
                    diag = min(abs(dx) / 2.0, 4.5)
                    y_bend1 = max(sy + 1.0, track_y - diag)
                    y_bend2 = track_y
                    y_bend3 = min(ey - 1.0, track_y + diag)
                    pts = (
                        f"{sx:.1f},{sy:.1f} "
                        f"{sx:.1f},{y_bend1:.1f} "
                        f"{sx + sign * diag:.1f},{y_bend2:.1f} "
                        f"{ex - sign * diag:.1f},{y_bend2:.1f} "
                        f"{ex:.1f},{y_bend3:.1f} "
                        f"{ex:.1f},{ey:.1f}"
                    )
                    svg.append(f'<polyline points="{pts}"/>')
                draw_pcb_edges(c)

        draw_pcb_edges(page_root)
        svg.append('</g>')
        svg.append('<g font-family="Times New Roman, serif" font-size="9.5" text-anchor="middle">')

        def draw_nodes(node):
            if node.is_stub:
                svg.append(f'<circle cx="{node.x:.1f}" cy="{node.y:.1f}" r="{R + 2.0}" fill="#fff8dc" stroke="black" stroke-width="0.9"/>')
                svg.append(f'<circle cx="{node.x:.1f}" cy="{node.y:.1f}" r="{R}" fill="#fff8dc" stroke="black" stroke-width="0.7"/>')
                svg.append(f'<text x="{node.x:.1f}" y="{node.y:.1f}" dy="0.35em" font-weight="bold">{html.escape(node.label)}</text>')
            else:
                fill = "#eeeeee" if node.label in NONTERMINALS else "#ffffff"
                svg.append(f'<circle cx="{node.x:.1f}" cy="{node.y:.1f}" r="{R}" fill="{fill}" stroke="black" stroke-width="0.8"/>')
                svg.append(f'<text x="{node.x:.1f}" y="{node.y:.1f}" dy="0.35em">{html.escape(node.label)}</text>')

            if id(node) in placements:
                tx, ty, anchor, bx1, by1, bx2, by2, leader = placements[id(node)]
                lx1, ly1, lx2, ly2 = leader
                svg.append(f'<line x1="{lx1:.1f}" y1="{ly1:.1f}" x2="{lx2:.1f}" y2="{ly2:.1f}" stroke="black" stroke-width="0.7" stroke-dasharray="2,2"/>')
                svg.append(f'<text x="{tx:.1f}" y="{ty:.1f}" dy="0.35em" text-anchor="{anchor}" font-size="8.5" font-weight="bold">{html.escape(node.link_note)}</text>')

            for c in node.children:
                draw_nodes(c)

        draw_nodes(page_root)
        svg.append('</g></g></svg>')

        filename = f"tree_page_{p_num}.svg"
        with open(filename, "w", encoding="utf-8") as f:
            f.write("\n".join(svg))
        print(f"Создан {filename} ({final_w}x{final_h}) | листьев: {count_leaves(page_root)} | переходов: {len(outgoing)}")


if __name__ == "__main__":
    input_file = sys.argv[1] if len(sys.argv) > 1 else "tree.txt"
    rules = read_rules_from_file(input_file)
    tree_root = build_tree(rules)
    tree_pages = split_into_pages(tree_root)
    render_pages(tree_pages)
