import os
import re
import sys
from dataclasses import dataclass, field
from typing import List, Tuple, Optional, Dict

# Содержимое вашего файла с правилами левостороннего вывода
DEFAULT_RULES_TEXT = """0   : S->Il;S             
3   : S->:tfi(P);S        
8   : P->t,P              
10  : P->t                
13  : S->:tfi(P);S        
18  : P->t                
21  : S->:tfi(P);S        
26  : P->t                
29  : S->tfi(F){N};S      
33  : F->ti               
37  : N->ti;N             
40  : N->i=E;N            
42  : E->i                
44  : N->w(E){N};N        
46  : E->iM               
47  : M->cE               
48  : E->l                
51  : N->i=E;N            
53  : E->i(W)M            
55  : W->iM               
56  : M->-E               
57  : E->l                
59  : M->+E               
60  : E->i(W)             
62  : W->iM               
63  : M->-E               
64  : E->l                
67  : N->i=E;             
69  : E->l                
73  : N->rE;              
74  : E->i                
78  : S->tfi(F){N};S      
82  : F->ti,F             
85  : F->ti               
89  : N->ti;N             
92  : N->ti;N             
95  : N->ti;N             
98  : N->ti;N             
101 : N->i=E;N            
103 : E->l                
105 : N->i=E;N            
107 : E->l                
109 : N->w(E){N};N        
111 : E->iM               
112 : M->cE               
113 : E->i                
116 : N->i=E;N            
118 : E->l                
120 : N->w(E){N};N        
122 : E->iM               
123 : M->cE               
124 : E->l                
127 : N->w(E){N};N        
129 : E->iM               
130 : M->cE               
131 : E->l                
134 : N->b;               
138 : N->w(E){N};N        
140 : E->iM               
141 : M->cE               
142 : E->l                
145 : N->i=E;N            
147 : E->(E)M             
148 : E->(E)M             
149 : E->iM               
150 : M->*E               
151 : E->lM               
152 : M->+E               
153 : E->i                
155 : M->&E               
156 : E->~E               
157 : E->i                
159 : M->|E               
160 : E->l                
162 : N->i=E;N            
164 : E->iM               
165 : M->+E               
166 : E->i                
168 : N->b;               
172 : N->i=E;             
174 : E->iM               
175 : M->+E               
176 : E->l                
180 : N->i=E;             
182 : E->iM               
183 : M->+E               
184 : E->l                
188 : N->rE;              
189 : E->i                
193 : S->tfi(F){N};S      
197 : F->ti,F             
200 : F->ti               
204 : N->ti;N             
207 : N->i=E;N            
209 : E->l                
211 : N->w(E){N};N        
213 : E->iM               
214 : M->cE               
215 : E->i                
218 : N->i=E;N            
220 : E->iM               
221 : M->+E               
222 : E->l                
224 : N->b;               
228 : N->w(E){N};N        
230 : E->iM               
231 : M->cE               
232 : E->i                
235 : N->i=E;N            
237 : E->iM               
238 : M->+E               
239 : E->l                
241 : N->b;               
245 : N->w(E){N};N        
247 : E->iM               
248 : M->cE               
249 : E->i                
252 : N->i=E;N            
254 : E->iM               
255 : M->+E               
256 : E->l                
258 : N->b;               
262 : N->w(E){N};N        
264 : E->iM               
265 : M->cE               
266 : E->i                
269 : N->i=E;N            
271 : E->iM               
272 : M->+E               
273 : E->l                
275 : N->b;               
279 : N->w(E){N};N        
281 : E->iM               
282 : M->cE               
283 : E->l                
286 : N->i=E;N            
288 : E->iM               
289 : M->+E               
290 : E->l                
292 : N->b;               
296 : N->w(E){N};N        
298 : E->iM               
299 : M->cE               
300 : E->l                
303 : N->i=E;N            
305 : E->iM               
306 : M->+E               
307 : E->l                
309 : N->b;               
313 : N->rE;              
314 : E->i                
318 : S->m{N};            
320 : N->ti;N             
323 : N->ti;N             
326 : N->ti;N             
329 : N->ti;N             
332 : N->ti;N             
335 : N->ti;N             
338 : N->ti;N             
341 : N->ti;N             
344 : N->ti;N             
347 : N->ti;N             
350 : N->ti;N             
353 : N->ti;N             
356 : N->ti;N             
359 : N->ti;N             
362 : N->i=E;N            
364 : E->l                
366 : N->i=E;N            
368 : E->l                
370 : N->i=E;N            
372 : E->l                
374 : N->i=E;N            
376 : E->l                
378 : N->pE;N             
379 : E->l                
381 : N->pE;N             
382 : E->i                
384 : N->pE;N             
385 : E->l                
387 : N->pE;N             
388 : E->i                
390 : N->pE;N             
391 : E->l                
393 : N->pE;N             
394 : E->i                
396 : N->pE;N             
397 : E->l                
399 : N->pE;N             
400 : E->i                
402 : N->i=E;N            
404 : E->(E)M             
405 : E->lM               
406 : M->+E               
407 : E->l                
409 : M->*E               
410 : E->(E)M             
411 : E->lM               
412 : M->-E               
413 : E->l                
415 : M->+E               
416 : E->(E)M             
417 : E->~E               
418 : E->lM               
419 : M->&E               
420 : E->l                
422 : M->|E               
423 : E->l                
425 : N->pE;N             
426 : E->l                
428 : N->pE;N             
429 : E->i                
431 : N->i=E;N            
433 : E->i(W)             
435 : W->l,W              
437 : W->l                
440 : N->i=E;N            
442 : E->i(W)             
444 : W->i                
447 : N->i=E;N            
449 : E->i(W)             
451 : W->l                
454 : N->pE;N             
455 : E->l                
457 : N->pE;N             
458 : E->l                
460 : N->pE;N             
461 : E->i                
463 : N->pE;N             
464 : E->l                
466 : N->pE;N             
467 : E->i                
469 : N->i=E;N            
471 : E->i(W)             
473 : W->l                
476 : N->i=E;N            
478 : E->i(W)             
480 : W->l,W              
482 : W->l                
485 : N->i=E;N            
487 : E->i(W)             
489 : W->l,W              
491 : W->l                
494 : N->pE;N             
495 : E->l                
497 : N->pE;N             
498 : E->l                
500 : N->pE;N             
501 : E->i                
503 : N->pE;N             
504 : E->l                
506 : N->pE;N             
507 : E->i                
509 : N->pE;N             
510 : E->l                
512 : N->pE;N             
513 : E->i                
515 : N->pE;N             
516 : E->l                
518 : N->pE;N             
519 : E->l                
521 : N->gi;N             
524 : N->pE;N             
525 : E->l                
527 : N->pE;N             
528 : E->iM               
529 : M->+E               
530 : E->l                
532 : N->pE;N             
533 : E->l                
535 : N->gi;N             
538 : N->pE;N             
539 : E->l                
541 : N->pE;N             
542 : E->i                
544 : N->pE;N             
545 : E->l                
547 : N->gi;N             
550 : N->pE;N             
551 : E->l                
553 : N->pE;N             
554 : E->i                
556 : N->rE;              
557 : E->l"""


@dataclass
class TreeNode:
    label: str
    children: List["TreeNode"] = field(default_factory=list)
    x: float = 0.0
    y: float = 0.0


def parse_derivation_rules(text: str) -> List[Tuple[str, str]]:
    """Извлекает пары (нетерминал, правая часть) из строк лога разбора."""
    rules: List[Tuple[str, str]] = []
    for line in text.splitlines():
        line = line.strip()
        if not line:
            continue
        match = re.match(r"^\d+\s*:\s*([A-Z])->(.*)$", line)
        if match:
            lhs = match.group(1)
            rhs = match.group(2).strip()
            rules.append((lhs, rhs))
    return rules


def build_parse_tree(rules: List[Tuple[str, str]]) -> Optional[TreeNode]:
    """Строит дерево разбора по последовательности правил левостороннего вывода."""
    if not rules:
        return None

    non_terminals = {lhs for lhs, _ in rules}

    root = TreeNode(rules[0][0])
    stack: List[TreeNode] = [root]

    for lhs, rhs in rules:
        if not stack:
            break
        current = stack.pop()
        if current.label != lhs:
            raise ValueError(f"Ожидался нетерминал '{current.label}', но получено правило для '{lhs}'")

        children = [TreeNode(ch) for ch in rhs]
        current.children = children

        for child in reversed(children):
            if child.label in non_terminals:
                stack.append(child)

    return root


def _shift_subtree(node: TreeNode, dx: float) -> None:
    if dx == 0.0:
        return
    node.x += dx
    for child in node.children:
        _shift_subtree(child, dx)


def _shift_contour(contour: Dict[int, float], dx: float) -> Dict[int, float]:
    return {d: x + dx for d, x in contour.items()}


def _merge_contours(
    left1: Dict[int, float],
    right1: Dict[int, float],
    left2: Dict[int, float],
    right2: Dict[int, float],
) -> Tuple[Dict[int, float], Dict[int, float]]:
    merged_left = dict(left1)
    merged_right = dict(right1)
    for d, lx in left2.items():
        if d not in merged_left or lx < merged_left[d]:
            merged_left[d] = lx
    for d, rx in right2.items():
        if d not in merged_right or rx > merged_right[d]:
            merged_right[d] = rx
    return merged_left, merged_right


def _min_separation(right_contour: Dict[int, float], left_contour: Dict[int, float], min_h_dist: float) -> float:
    """Минимальный сдвиг вправо, чтобы поддеревья на нижних уровнях не пересекались."""
    common = set(right_contour.keys()) & set(left_contour.keys())
    if not common:
        return 0.0
    return max(right_contour[d] - left_contour[d] + min_h_dist for d in common)


def compute_layout(
    node: TreeNode,
    depth: int = 0,
    min_h_dist: float = 34.0,
    v_spacing: float = 82.0,
    top_margin: float = 25.0,
) -> Tuple[Dict[int, float], Dict[int, float]]:
    """
    Укладка дерева строго по образцу:
    1. Все дочерние узлы одного правила ставятся вплотную друг к другу слева направо
       (без разрыва скобок и точек с запятой от левой части правила).
    2. Каждый раскрываемый нетерминал локально центрирует своих потомков строго под собой,
       а сам отодвигается вправо ровно настолько, чтобы его потомки на нижних уровнях
       не наезжали на потомков левых соседей.
    3. Родительский узел ставится ровно по центру над линией своих дочерних узлов.
    """
    node.y = top_margin + depth * v_spacing

    if not node.children:
        node.x = 0.0
        return {depth: 0.0}, {depth: 0.0}

    child_data: List[Tuple[TreeNode, Dict[int, float], Dict[int, float]]] = []
    for child in node.children:
        l_cont, r_cont = compute_layout(child, depth + 1, min_h_dist, v_spacing, top_margin)
        dx_to_zero = -child.x
        _shift_subtree(child, dx_to_zero)
        l_cont = _shift_contour(l_cont, dx_to_zero)
        r_cont = _shift_contour(r_cont, dx_to_zero)
        child_data.append((child, l_cont, r_cont))

    placed_left: Dict[int, float] = {}
    placed_right: Dict[int, float] = {}
    child_positions: List[float] = []

    for i, (child, c_left, c_right) in enumerate(child_data):
        if i == 0:
            pos = 0.0
        else:
            # Ставим узел сразу за предыдущим соседом (min_pos) или чуть правее (sep),
            # если его раскрываемое поддерево на глубине > depth + 1 пересекается с левыми ветвями
            min_pos = child_positions[-1] + min_h_dist
            sep = _min_separation(placed_right, c_left, min_h_dist)
            pos = max(min_pos, sep)

        child_positions.append(pos)
        s_left = _shift_contour(c_left, pos)
        s_right = _shift_contour(c_right, pos)

        if i == 0:
            placed_left, placed_right = s_left, s_right
        else:
            placed_left, placed_right = _merge_contours(placed_left, placed_right, s_left, s_right)

    for (child, _, _), pos in zip(child_data, child_positions):
        _shift_subtree(child, pos)

    parent_x = (child_positions[0] + child_positions[-1]) / 2.0
    node.x = parent_x

    placed_left[depth] = parent_x
    placed_right[depth] = parent_x

    return placed_left, placed_right


def get_tree_bounds(node: TreeNode) -> Tuple[float, float, float, float]:
    """Возвращает (min_x, max_x, min_y, max_y) центров всех узлов."""
    min_x = max_x = node.x
    min_y = max_y = node.y
    for child in node.children:
        c_min_x, c_max_x, c_min_y, c_max_y = get_tree_bounds(child)
        min_x = min(min_x, c_min_x)
        max_x = max(max_x, c_max_x)
        min_y = min(min_y, c_min_y)
        max_y = max(max_y, c_max_y)
    return min_x, max_x, min_y, max_y


def escape_xml(text: str) -> str:
    return (
        text.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
        .replace('"', "&quot;")
        .replace("'", "&apos;")
    )


def generate_tree_svg(
    root: TreeNode,
    output_path: str = "tree.svg",
    node_radius: float = 15.0,
    min_h_dist: float = 34.0,
    v_spacing: float = 82.0,
    padding: float = 24.0,
) -> str:
    """Генерирует SVG-файл с компактным расположением дочерних узлов под родителем."""
    compute_layout(
        root,
        depth=0,
        min_h_dist=min_h_dist,
        v_spacing=v_spacing,
        top_margin=padding + node_radius,
    )

    min_x, max_x, _, max_y = get_tree_bounds(root)
    offset_x = (padding + node_radius) - min_x
    _shift_subtree(root, offset_x)

    svg_width = (max_x - min_x) + 2 * (padding + node_radius)
    svg_height = max_y + node_radius + padding

    edges_svg: List[str] = []
    nodes_svg: List[str] = []

    def traverse(node: TreeNode) -> None:
        for child in node.children:
            edges_svg.append(
                f'  <line x1="{node.x:.2f}" y1="{node.y:.2f}" '
                f'x2="{child.x:.2f}" y2="{child.y:.2f}" />'
            )
            traverse(child)

        nodes_svg.append(
            f'  <circle cx="{node.x:.2f}" cy="{node.y:.2f}" r="{node_radius}" />'
        )
        nodes_svg.append(
            f'  <text x="{node.x:.2f}" y="{node.y:.2f}">{escape_xml(node.label)}</text>'
        )

    traverse(root)

    svg_content = "\n".join(
        [
            f'<svg xmlns="http://www.w3.org/2000/svg" width="{svg_width:.0f}" height="{svg_height:.0f}" '
            f'viewBox="0 0 {svg_width:.0f} {svg_height:.0f}">',
            "  <style>",
            "    line { stroke: #111111; stroke-width: 1.5; }",
            "    circle { fill: #ffffff; stroke: #111111; stroke-width: 1.5; }",
            "    text { font-family: Arial, Helvetica, sans-serif; font-size: 13px; font-weight: bold; "
            "fill: #111111; text-anchor: middle; dominant-baseline: central; }",
            "  </style>",
            '  <rect width="100%" height="100%" fill="#ffffff" />',
            *edges_svg,
            *nodes_svg,
            "</svg>",
        ]
    )

    with open(output_path, "w", encoding="utf-8") as f:
        f.write(svg_content)

    return output_path


if __name__ == "__main__":
    if len(sys.argv) > 1 and os.path.isfile(sys.argv[1]):
        with open(sys.argv[1], "r", encoding="utf-8") as f:
            raw_text = f.read()
    else:
        raw_text = DEFAULT_RULES_TEXT

    rules = parse_derivation_rules(raw_text)
    tree_root = build_parse_tree(rules)

    if tree_root is not None:
        saved_file = generate_tree_svg(tree_root, output_path="tree.svg")
        print(f"Обработано правил: {len(rules)}. Дерево сохранено в {saved_file}")
    else:
        print("Не удалось найти правила вывода во входных данных.")
