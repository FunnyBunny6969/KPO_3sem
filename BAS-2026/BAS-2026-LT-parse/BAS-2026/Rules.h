#pragma once

#include "GRB.h"
#define GRB_ERROR_SERIES 600

namespace GRB
{
	Greibach greibach(NS('S'), TS('$'),         // стартовый символ, дно стека
		7,                                      // количество правил

		// 1. Правило S — структура программы
		Rule(NS('S'), GRB_ERROR_SERIES + 0,     // 600: Неверная структура программы
			12,
			Rule::Chain(3, TS('I'), TS('l'), TS(';')),
			Rule::Chain(4, TS('I'), TS('l'), TS(';'), NS('S')),

			Rule::Chain(5, TS('m'), TS('{'), NS('N'), TS('}'), TS(';')),
			Rule::Chain(6, TS('m'), TS('{'), NS('N'), TS('}'), TS(';'), NS('S')),

			Rule::Chain(9, TS('t'), TS('f'), TS('i'), TS('('), TS(')'), TS('{'), NS('N'), TS('}'), TS(';')),
			Rule::Chain(10, TS('t'), TS('f'), TS('i'), TS('('), TS(')'), TS('{'), NS('N'), TS('}'), TS(';'), NS('S')),

			Rule::Chain(10, TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), NS('N'), TS('}'), TS(';')),
			Rule::Chain(11, TS('t'), TS('f'), TS('i'), TS('('), NS('F'), TS(')'), TS('{'), NS('N'), TS('}'), TS(';'), NS('S')),

			// Прототипы внешних библиотечных функций: : short function foo(); и : short function pow(short, short);
			Rule::Chain(7, TS(':'), TS('t'), TS('f'), TS('i'), TS('('), TS(')'), TS(';')),
			Rule::Chain(8, TS(':'), TS('t'), TS('f'), TS('i'), TS('('), TS(')'), TS(';'), NS('S')),
			Rule::Chain(8, TS(':'), TS('t'), TS('f'), TS('i'), TS('('), NS('P'), TS(')'), TS(';')),
			Rule::Chain(9, TS(':'), TS('t'), TS('f'), TS('i'), TS('('), NS('P'), TS(')'), TS(';'), NS('S'))
		),

		// 2. Правило N — операторы внутри блока
		Rule(NS('N'), GRB_ERROR_SERIES + 1,     // 601: Ошибочный оператор
			18,

			// Объявление переменной: short a;
			Rule::Chain(3, TS('t'), TS('i'), TS(';')),
			Rule::Chain(4, TS('t'), TS('i'), TS(';'), NS('N')),

			// Ввод переменной: get a;
			Rule::Chain(3, TS('g'), TS('i'), TS(';')),
			Rule::Chain(4, TS('g'), TS('i'), TS(';'), NS('N')),

			// Присваивание: a = E;
			Rule::Chain(4, TS('i'), TS('='), NS('E'), TS(';')),
			Rule::Chain(5, TS('i'), TS('='), NS('E'), TS(';'), NS('N')),

			// Вызов функции как отдельный оператор: foo(); или foo(W);
			Rule::Chain(4, TS('i'), TS('('), TS(')'), TS(';')),
			Rule::Chain(5, TS('i'), TS('('), TS(')'), TS(';'), NS('N')),
			Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), TS(';')),
			Rule::Chain(6, TS('i'), TS('('), NS('W'), TS(')'), TS(';'), NS('N')),

			// Вывод: print E;
			Rule::Chain(3, TS('p'), NS('E'), TS(';')),
			Rule::Chain(4, TS('p'), NS('E'), TS(';'), NS('N')),

			// Возврат: return E;
			Rule::Chain(3, TS('r'), NS('E'), TS(';')),
			Rule::Chain(4, TS('r'), NS('E'), TS(';'), NS('N')),

			// Цикл WHILE: while (E) { N };
			Rule::Chain(8, TS('w'), TS('('), NS('E'), TS(')'), TS('{'), NS('N'), TS('}'), TS(';')),
			Rule::Chain(9, TS('w'), TS('('), NS('E'), TS(')'), TS('{'), NS('N'), TS('}'), TS(';'), NS('N')),

			// Оператор break;
			Rule::Chain(2, TS('b'), TS(';')),
			Rule::Chain(3, TS('b'), TS(';'), NS('N'))
		),

		// 3. Правило E — выражения
		Rule(NS('E'), GRB_ERROR_SERIES + 2,     // 602: Ошибка в выражении
			14,

			Rule::Chain(3, TS('i'), TS('('), TS(')')),
			Rule::Chain(4, TS('i'), TS('('), TS(')'), NS('M')),

			Rule::Chain(4, TS('i'), TS('('), NS('W'), TS(')')),
			Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('M')),

			Rule::Chain(1, TS('i')),
			Rule::Chain(2, TS('i'), NS('M')),
			Rule::Chain(1, TS('l')),
			Rule::Chain(2, TS('l'), NS('M')),

			Rule::Chain(3, TS('('), NS('E'), TS(')')),
			Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),

			Rule::Chain(2, TS('-'), NS('E')),
			Rule::Chain(3, TS('-'), NS('E'), NS('M')),

			Rule::Chain(2, TS('~'), NS('E')),
			Rule::Chain(3, TS('~'), NS('E'), NS('M'))
		),

		// 4. Правило M — бинарные операции
		Rule(NS('M'), GRB_ERROR_SERIES + 3,     // 603: Ошибка, неверная арифметическая операция
			14,

			Rule::Chain(2, TS('+'), NS('E')),
			Rule::Chain(3, TS('+'), NS('E'), NS('M')),

			Rule::Chain(2, TS('-'), NS('E')),
			Rule::Chain(3, TS('-'), NS('E'), NS('M')),

			Rule::Chain(2, TS('*'), NS('E')),
			Rule::Chain(3, TS('*'), NS('E'), NS('M')),

			Rule::Chain(2, TS('/'), NS('E')),
			Rule::Chain(3, TS('/'), NS('E'), NS('M')),

			Rule::Chain(2, TS('&'), NS('E')),
			Rule::Chain(3, TS('&'), NS('E'), NS('M')),

			Rule::Chain(2, TS('|'), NS('E')),
			Rule::Chain(3, TS('|'), NS('E'), NS('M')),

			Rule::Chain(2, TS('c'), NS('E')),
			Rule::Chain(3, TS('c'), NS('E'), NS('M'))
		),

		// 5. Правило F — список параметров при объявлении функции
		Rule(NS('F'), GRB_ERROR_SERIES + 4,     // 604: Ошибка в параметрах функции
			2,
			Rule::Chain(2, TS('t'), TS('i')),
			Rule::Chain(4, TS('t'), TS('i'), TS(','), NS('F'))
		),

		// 6. Правило W — аргументы при вызове функции (теперь поддерживает скобки и вложенные вызовы!)
		Rule(NS('W'), GRB_ERROR_SERIES + 5,     // 605: Ошибка в параметрах вызываемой функции
			28,

			// Одиночный аргумент-выражение
			Rule::Chain(3, TS('i'), TS('('), TS(')')),
			Rule::Chain(4, TS('i'), TS('('), TS(')'), NS('M')),
			Rule::Chain(4, TS('i'), TS('('), NS('W'), TS(')')),
			Rule::Chain(5, TS('i'), TS('('), NS('W'), TS(')'), NS('M')),
			Rule::Chain(1, TS('i')),
			Rule::Chain(2, TS('i'), NS('M')),
			Rule::Chain(1, TS('l')),
			Rule::Chain(2, TS('l'), NS('M')),
			Rule::Chain(3, TS('('), NS('E'), TS(')')),
			Rule::Chain(4, TS('('), NS('E'), TS(')'), NS('M')),
			Rule::Chain(2, TS('-'), NS('E')),
			Rule::Chain(3, TS('-'), NS('E'), NS('M')),
			Rule::Chain(2, TS('~'), NS('E')),
			Rule::Chain(3, TS('~'), NS('E'), NS('M')),

			// Аргумент-выражение + запятая + остальные аргументы
			Rule::Chain(5, TS('i'), TS('('), TS(')'), TS(','), NS('W')),
			Rule::Chain(6, TS('i'), TS('('), TS(')'), NS('M'), TS(','), NS('W')),
			Rule::Chain(6, TS('i'), TS('('), NS('W'), TS(')'), TS(','), NS('W')),
			Rule::Chain(7, TS('i'), TS('('), NS('W'), TS(')'), NS('M'), TS(','), NS('W')),
			Rule::Chain(3, TS('i'), TS(','), NS('W')),
			Rule::Chain(4, TS('i'), NS('M'), TS(','), NS('W')),
			Rule::Chain(3, TS('l'), TS(','), NS('W')),
			Rule::Chain(4, TS('l'), NS('M'), TS(','), NS('W')),
			Rule::Chain(5, TS('('), NS('E'), TS(')'), TS(','), NS('W')),
			Rule::Chain(6, TS('('), NS('E'), TS(')'), NS('M'), TS(','), NS('W')),
			Rule::Chain(4, TS('-'), NS('E'), TS(','), NS('W')),
			Rule::Chain(5, TS('-'), NS('E'), NS('M'), TS(','), NS('W')),
			Rule::Chain(4, TS('~'), NS('E'), TS(','), NS('W')),
			Rule::Chain(5, TS('~'), NS('E'), NS('M'), TS(','), NS('W'))
		),

		// 7. Правило P — список типов параметров в прототипе внешней функции
		Rule(NS('P'), GRB_ERROR_SERIES + 4,     // 604: Ошибка в параметрах функции
		2,
		Rule::Chain(1, TS('t')),
		Rule::Chain(3, TS('t'), TS(','), NS('P'))
		)
	);
}
