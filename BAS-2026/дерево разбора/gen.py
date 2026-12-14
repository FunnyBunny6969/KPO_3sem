rules_text = """
0   : S->Il;S             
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
557 : E->l  
"""

import html

NONTERMINALS = set("SNEPMFW")

class Node:
    def __init__(self, label):
        self.label = label
        self.children = []
        self.x = 0.0
        self.y = 0.0

lines = [line.strip() for line in rules_text.strip().splitlines() if "->" in line]
root = None
stack = []

for line in lines:
    left_part, rhs = line.split("->", 1)
    lhs = left_part.split(":")[-1].strip()
    rhs = rhs.strip()

    if root is None:
        root = Node(lhs)
        current = root
    else:
        current = stack.pop()

    nt_children = []
    for ch in rhs:
        child = Node(ch)
        current.children.append(child)
        if ch in NONTERMINALS:
            nt_children.append(child)

    for child in reversed(nt_children):
        stack.append(child)

DX = 16.0   # компактный шаг по горизонтали
DY = 32.0   # компактный шаг по вертикали
R = 7.0     # радиус кружочка

leaf_x = 0.0
max_y = 0.0

def layout(node, depth=0):
    global leaf_x, max_y
    node.y = depth * DY + 20.0
    if node.y > max_y:
        max_y = node.y

    if not node.children:
        node.x = leaf_x + 20.0
        leaf_x += DX
    else:
        for c in node.children:
            layout(c, depth + 1)
        node.x = (node.children[0].x + node.children[-1].x) / 2.0

layout(root)

width = int(leaf_x + 40)
height = int(max_y + 30)

svg = [
    f'<svg xmlns="http://w3.org" width="{width}" height="{height}" viewBox="0 0 {width} {height}">',
    '<rect width="100%" height="100%" fill="white"/>',
    '<g fill="none" stroke="black" stroke-width="0.75">'
]

def draw_edges(node):
    if not node.children:
        return
    # Коридор разводки строго в свободной полосе между уровнями (не задевает кружки)
    bus_y = node.y + DY * 0.48
    # Вертикальный спуск от родителя до шины
    svg.append(f'<line x1="{node.x:.1f}" y1="{node.y + R:.1f}" x2="{node.x:.1f}" y2="{bus_y:.1f}"/>')
    # Горизонтальная шина от первого до последнего ребёнка
    x1 = min(node.x, node.children[0].x)
    x2 = max(node.x, node.children[-1].x)
    svg.append(f'<line x1="{x1:.1f}" y1="{bus_y:.1f}" x2="{x2:.1f}" y2="{bus_y:.1f}"/>')
    # Вертикальные отводы к каждому ребёнку
    for c in node.children:
        svg.append(f'<line x1="{c.x:.1f}" y1="{bus_y:.1f}" x2="{c.x:.1f}" y2="{c.y - R:.1f}"/>')
        draw_edges(c)

draw_edges(root)
svg.append('</g>')
svg.append('<g font-family="Arial" font-size="8.5" text-anchor="middle" dominant-baseline="central">')

def draw_nodes(node):
    fill = "#ebebeb" if node.label in NONTERMINALS else "#ffffff"
    svg.append(f'<circle cx="{node.x:.1f}" cy="{node.y:.1f}" r="{R}" fill="{fill}" stroke="black" stroke-width="0.8"/>')
    svg.append(f'<text x="{node.x:.1f}" y="{node.y:.1f}">{html.escape(node.label)}</text>')
    for c in node.children:
        draw_nodes(c)

draw_nodes(root)
svg.append('</g></svg>')

with open("parse_tree.svg", "w", encoding="utf-8") as f:
    f.write("\n".join(svg))

print(f"Готово! Создан файл parse_tree.svg ({width}x{height})")
