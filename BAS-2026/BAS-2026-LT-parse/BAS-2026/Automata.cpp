#include "stdafx.h"
#include "Automata.h"

namespace Automata {
	bool executeAutomata(const FST::FST& automata, const char* text) {
		FST::FST tempAutomata(text, automata.nstates);
		for (short i = 0; i < automata.nstates; i++) {
			short nRel = automata.nodes[i].n_relation;
			tempAutomata.nodes[i].n_relation = nRel;
			if (nRel > 0) {
				tempAutomata.nodes[i].relations = new FST::RELATION[nRel];
				for (short j = 0; j < nRel; j++) {
					tempAutomata.nodes[i].relations[j] = automata.nodes[i].relations[j];
				}
			}
		}
		return FST::execute(tempAutomata);
	}



	char getLexemeCode(const char* text) {
		if (executeAutomata(BREAK, text))              return LEX_BREAK;
		if (executeAutomata(SHORT, text))              return LEX_SHORT;
		if (executeAutomata(CHAR, text))               return LEX_CHAR;
		if (executeAutomata(STRING, text))             return LEX_STRING;
		if (executeAutomata(FUNCTION, text))           return LEX_FUNCTION;
		if (executeAutomata(RETURN, text))             return LEX_RETURN;
		if (executeAutomata(PRINT, text))              return LEX_PRINT;
		if (executeAutomata(GET, text))                return LEX_GET;
		if (executeAutomata(MAIN, text))               return LEX_MAIN;
		if (executeAutomata(WHILE, text))              return LEX_WHILE;
		if (executeAutomata(IMPORT, text))             return LEX_IMPORT;
		if (executeAutomata(IDENTIFIER, text))         return LEX_ID;
		if (executeAutomata(HEX_NUMBER_LITERAL, text)) return LEX_LITERAL;
		if (executeAutomata(NUMBER_LITERAL, text))     return LEX_LITERAL;
		if (executeAutomata(CHAR_LITERAL, text))       return LEX_LITERAL;
		if (executeAutomata(STRING_LITERAL, text))     return LEX_LITERAL;
		if (executeAutomata(COMP_OPERATOR, text))      return LEX_COMP;
		if (executeAutomata(SEMICOLON, text))          return LEX_SEMICOLON;
		if (executeAutomata(COLON, text))              return LEX_COLON;
		if (executeAutomata(COMMA, text))              return LEX_COMMA;
		if (executeAutomata(LEFTPAREN, text))          return LEX_LEFTHESIS;
		if (executeAutomata(RIGHTPAREN, text))         return LEX_RIGHTHESIS;
		if (executeAutomata(LEFTBRACE, text))          return LEX_LEFTBRACE;
		if (executeAutomata(RIGHTBRACE, text))         return LEX_RIGHTBRACE;
		if (executeAutomata(ASSIGN, text))             return LEX_EQUALS;
		if (executeAutomata(PLUS, text))               return LEX_PLUS;
		if (executeAutomata(MINUS, text))              return LEX_MINUS;
		if (executeAutomata(STAR, text))               return LEX_STAR;
		if (executeAutomata(SLASH, text))              return LEX_DIRSLASH;
		if (executeAutomata(BIT_AND, text))            return LEX_BIT_AND;
		if (executeAutomata(BIT_OR, text))             return LEX_BIT_OR;
		if (executeAutomata(BIT_NOT, text))            return LEX_BIT_NOT;
		return LEX_UNKNOWN;
	}


	// ========== КЛЮЧЕВЫЕ СЛОВА ==========
	const FST::FST SHORT = FST::FST(
		"", 6,
		FST::NODE(1, FST::RELATION('s', 1)),
		FST::NODE(1, FST::RELATION('h', 2)),
		FST::NODE(1, FST::RELATION('o', 3)),
		FST::NODE(1, FST::RELATION('r', 4)),
		FST::NODE(1, FST::RELATION('t', 5)),
		FST::NODE()
	);

	const FST::FST STRING = FST::FST(
		"", 7,
		FST::NODE(1, FST::RELATION('s', 1)),
		FST::NODE(1, FST::RELATION('t', 2)),
		FST::NODE(1, FST::RELATION('r', 3)),
		FST::NODE(1, FST::RELATION('i', 4)),
		FST::NODE(1, FST::RELATION('n', 5)),
		FST::NODE(1, FST::RELATION('g', 6)),
		FST::NODE()
	);

	const FST::FST CHAR = FST::FST(
		"", 5,
		FST::NODE(1, FST::RELATION('c', 1)),
		FST::NODE(1, FST::RELATION('h', 2)),
		FST::NODE(1, FST::RELATION('a', 3)),
		FST::NODE(1, FST::RELATION('r', 4)),
		FST::NODE()
	);

	const FST::FST BREAK = FST::FST(
		"", 6,
		FST::NODE(1, FST::RELATION('b', 1)),
		FST::NODE(1, FST::RELATION('r', 2)),
		FST::NODE(1, FST::RELATION('e', 3)),
		FST::NODE(1, FST::RELATION('a', 4)),
		FST::NODE(1, FST::RELATION('k', 5)),
		FST::NODE()
	);

	const FST::FST FUNCTION = FST::FST(
		"", 9,
		FST::NODE(1, FST::RELATION('f', 1)),
		FST::NODE(1, FST::RELATION('u', 2)),
		FST::NODE(1, FST::RELATION('n', 3)),
		FST::NODE(1, FST::RELATION('c', 4)),
		FST::NODE(1, FST::RELATION('t', 5)),
		FST::NODE(1, FST::RELATION('i', 6)),
		FST::NODE(1, FST::RELATION('o', 7)),
		FST::NODE(1, FST::RELATION('n', 8)),
		FST::NODE()
	);

	const FST::FST RETURN = FST::FST(
		"", 7,
		FST::NODE(1, FST::RELATION('r', 1)),
		FST::NODE(1, FST::RELATION('e', 2)),
		FST::NODE(1, FST::RELATION('t', 3)),
		FST::NODE(1, FST::RELATION('u', 4)),
		FST::NODE(1, FST::RELATION('r', 5)),
		FST::NODE(1, FST::RELATION('n', 6)),
		FST::NODE()
	);

	const FST::FST PRINT = FST::FST(
		"", 6,
		FST::NODE(1, FST::RELATION('p', 1)),
		FST::NODE(1, FST::RELATION('r', 2)),
		FST::NODE(1, FST::RELATION('i', 3)),
		FST::NODE(1, FST::RELATION('n', 4)),
		FST::NODE(1, FST::RELATION('t', 5)),
		FST::NODE()
	);

	const FST::FST GET = FST::FST(
		"", 4,
		FST::NODE(1, FST::RELATION('g', 1)),
		FST::NODE(1, FST::RELATION('e', 2)),
		FST::NODE(1, FST::RELATION('t', 3)),
		FST::NODE()
	);

	const FST::FST MAIN = FST::FST(
		"", 5,
		FST::NODE(1, FST::RELATION('m', 1)),
		FST::NODE(1, FST::RELATION('a', 2)),
		FST::NODE(1, FST::RELATION('i', 3)),
		FST::NODE(1, FST::RELATION('n', 4)),
		FST::NODE()
	);

	const FST::FST WHILE = FST::FST(
		"", 6,
		FST::NODE(1, FST::RELATION('w', 1)),
		FST::NODE(1, FST::RELATION('h', 2)),
		FST::NODE(1, FST::RELATION('i', 3)),
		FST::NODE(1, FST::RELATION('l', 4)),
		FST::NODE(1, FST::RELATION('e', 5)),
		FST::NODE()
	);

	const FST::FST IMPORT = FST::FST(
		"", 7,
		FST::NODE(1, FST::RELATION('i', 1)),
		FST::NODE(1, FST::RELATION('m', 2)),
		FST::NODE(1, FST::RELATION('p', 3)),
		FST::NODE(1, FST::RELATION('o', 4)),
		FST::NODE(1, FST::RELATION('r', 5)),
		FST::NODE(1, FST::RELATION('t', 6)),
		FST::NODE()
	);

	// ========== ИДЕНТИФИКАТОРЫ И ЛИТЕРАЛЫ ==========
	const FST::FST IDENTIFIER = FST::FST(
		"", 2,
		FST::NODE(52,  // начальное состояние: только буквы
			FST::RELATION('a', 1), FST::RELATION('b', 1), FST::RELATION('c', 1),
			FST::RELATION('d', 1), FST::RELATION('e', 1), FST::RELATION('f', 1),
			FST::RELATION('g', 1), FST::RELATION('h', 1), FST::RELATION('i', 1),
			FST::RELATION('j', 1), FST::RELATION('k', 1), FST::RELATION('l', 1),
			FST::RELATION('m', 1), FST::RELATION('n', 1), FST::RELATION('o', 1),
			FST::RELATION('p', 1), FST::RELATION('q', 1), FST::RELATION('r', 1),
			FST::RELATION('s', 1), FST::RELATION('t', 1), FST::RELATION('u', 1),
			FST::RELATION('v', 1), FST::RELATION('w', 1), FST::RELATION('x', 1),
			FST::RELATION('y', 1), FST::RELATION('z', 1),

			FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1),
			FST::RELATION('D', 1), FST::RELATION('E', 1), FST::RELATION('F', 1),
			FST::RELATION('G', 1), FST::RELATION('H', 1), FST::RELATION('I', 1),
			FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1),
			FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1),
			FST::RELATION('P', 1), FST::RELATION('Q', 1), FST::RELATION('R', 1),
			FST::RELATION('S', 1), FST::RELATION('T', 1), FST::RELATION('U', 1),
			FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1),
			FST::RELATION('Y', 1), FST::RELATION('Z', 1)
		),
		FST::NODE(63,  // последующие состояния: буквы, цифры, подчеркивание
			FST::RELATION('a', 1), FST::RELATION('b', 1), FST::RELATION('c', 1),
			FST::RELATION('d', 1), FST::RELATION('e', 1), FST::RELATION('f', 1),
			FST::RELATION('g', 1), FST::RELATION('h', 1), FST::RELATION('i', 1),
			FST::RELATION('j', 1), FST::RELATION('k', 1), FST::RELATION('l', 1),
			FST::RELATION('m', 1), FST::RELATION('n', 1), FST::RELATION('o', 1),
			FST::RELATION('p', 1), FST::RELATION('q', 1), FST::RELATION('r', 1),
			FST::RELATION('s', 1), FST::RELATION('t', 1), FST::RELATION('u', 1),
			FST::RELATION('v', 1), FST::RELATION('w', 1), FST::RELATION('x', 1),
			FST::RELATION('y', 1), FST::RELATION('z', 1),
			FST::RELATION('A', 1), FST::RELATION('B', 1), FST::RELATION('C', 1),
			FST::RELATION('D', 1), FST::RELATION('E', 1), FST::RELATION('F', 1),
			FST::RELATION('G', 1), FST::RELATION('H', 1), FST::RELATION('I', 1),
			FST::RELATION('J', 1), FST::RELATION('K', 1), FST::RELATION('L', 1),
			FST::RELATION('M', 1), FST::RELATION('N', 1), FST::RELATION('O', 1),
			FST::RELATION('P', 1), FST::RELATION('Q', 1), FST::RELATION('R', 1),
			FST::RELATION('S', 1), FST::RELATION('T', 1), FST::RELATION('U', 1),
			FST::RELATION('V', 1), FST::RELATION('W', 1), FST::RELATION('X', 1),
			FST::RELATION('Y', 1), FST::RELATION('Z', 1),
			FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1),
			FST::RELATION('3', 1), FST::RELATION('4', 1), FST::RELATION('5', 1),
			FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1),
			FST::RELATION('9', 1), FST::RELATION('_', 1)
		)
	);


	const FST::FST HEX_NUMBER_LITERAL = FST::FST(
		"", 5,
		// Состояние 0: '-' ведёт в 1, '0' сразу ведёт в 2
		FST::NODE(2, FST::RELATION('-', 1), FST::RELATION('0', 2)),
		// Состояние 1: после '-' обязательно идёт '0' -> в 2
		FST::NODE(1, FST::RELATION('0', 2)),
		// Состояние 2: 'x' или 'X' -> в 3
		FST::NODE(2, FST::RELATION('x', 3), FST::RELATION('X', 3)),
		// Состояние 3: первая hex-цифра -> в конечное 4
		FST::NODE(22,
			FST::RELATION('0', 4), FST::RELATION('1', 4), FST::RELATION('2', 4),
			FST::RELATION('3', 4), FST::RELATION('4', 4), FST::RELATION('5', 4),
			FST::RELATION('6', 4), FST::RELATION('7', 4), FST::RELATION('8', 4),
			FST::RELATION('9', 4), FST::RELATION('A', 4), FST::RELATION('B', 4),
			FST::RELATION('C', 4), FST::RELATION('D', 4), FST::RELATION('E', 4),
			FST::RELATION('F', 4), FST::RELATION('a', 4), FST::RELATION('b', 4),
			FST::RELATION('c', 4), FST::RELATION('d', 4), FST::RELATION('e', 4),
			FST::RELATION('f', 4)
		),
		// Состояние 4: остальные hex-цифры
		FST::NODE(22,
			FST::RELATION('0', 4), FST::RELATION('1', 4), FST::RELATION('2', 4),
			FST::RELATION('3', 4), FST::RELATION('4', 4), FST::RELATION('5', 4),
			FST::RELATION('6', 4), FST::RELATION('7', 4), FST::RELATION('8', 4),
			FST::RELATION('9', 4), FST::RELATION('A', 4), FST::RELATION('B', 4),
			FST::RELATION('C', 4), FST::RELATION('D', 4), FST::RELATION('E', 4),
			FST::RELATION('F', 4), FST::RELATION('a', 4), FST::RELATION('b', 4),
			FST::RELATION('c', 4), FST::RELATION('d', 4), FST::RELATION('e', 4),
			FST::RELATION('f', 4)
		)
	);


	const FST::FST NUMBER_LITERAL = FST::FST(
		"", 3,
		// Состояние 0 (Начальное): '-' ведет в 1, любая цифра '0'..'9' сразу в конечное 2
		FST::NODE(11,
			FST::RELATION('-', 1),
			FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2),
			FST::RELATION('3', 2), FST::RELATION('4', 2), FST::RELATION('5', 2),
			FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2),
			FST::RELATION('9', 2)
		),
		// Состояние 1 (После знака '-'): любая цифра '0'..'9' ведет в конечное 2
		FST::NODE(10,
			FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2),
			FST::RELATION('3', 2), FST::RELATION('4', 2), FST::RELATION('5', 2),
			FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2),
			FST::RELATION('9', 2)
		),
		// Состояние 2 (Конечное с петлей): крутит любые последующие цифры '0'..'9'
		FST::NODE(10,
			FST::RELATION('0', 2), FST::RELATION('1', 2), FST::RELATION('2', 2),
			FST::RELATION('3', 2), FST::RELATION('4', 2), FST::RELATION('5', 2),
			FST::RELATION('6', 2), FST::RELATION('7', 2), FST::RELATION('8', 2),
			FST::RELATION('9', 2)
		)
	);


	const FST::FST CHAR_LITERAL = FST::FST(
		"", 5,
		// Состояние 0: открывающая кавычка ' -> 1
		FST::NODE(1, FST::RELATION('\'', 1)),
		// Состояние 1: '\\' -> 2 (escape), любой другой одиночный символ -> 3
		FST::NODE(254,
			// Символы 0x01-0x1F (управляющие)
			FST::RELATION(0x01, 3), FST::RELATION(0x02, 3), FST::RELATION(0x03, 3),
			FST::RELATION(0x04, 3), FST::RELATION(0x05, 3), FST::RELATION(0x06, 3),
			FST::RELATION(0x07, 3), FST::RELATION(0x08, 3), FST::RELATION(0x09, 3),
			FST::RELATION(0x0A, 3), FST::RELATION(0x0B, 3), FST::RELATION(0x0C, 3),
			FST::RELATION(0x0D, 3), FST::RELATION(0x0E, 3), FST::RELATION(0x0F, 3),
			FST::RELATION(0x10, 3), FST::RELATION(0x11, 3), FST::RELATION(0x12, 3),
			FST::RELATION(0x13, 3), FST::RELATION(0x14, 3), FST::RELATION(0x15, 3),
			FST::RELATION(0x16, 3), FST::RELATION(0x17, 3), FST::RELATION(0x18, 3),
			FST::RELATION(0x19, 3), FST::RELATION(0x1A, 3), FST::RELATION(0x1B, 3),
			FST::RELATION(0x1C, 3), FST::RELATION(0x1D, 3), FST::RELATION(0x1E, 3),
			FST::RELATION(0x1F, 3),

			// Печатные символы 0x20-0x7E
			FST::RELATION(' ', 3), FST::RELATION('!', 3), FST::RELATION('"', 3),
			FST::RELATION('#', 3), FST::RELATION('$', 3), FST::RELATION('%', 3),
			FST::RELATION('&', 3), FST::RELATION('(', 3), FST::RELATION(')', 3),
			FST::RELATION('*', 3), FST::RELATION('+', 3), FST::RELATION(',', 3),
			FST::RELATION('-', 3), FST::RELATION('.', 3), FST::RELATION('/', 3),
			FST::RELATION('0', 3), FST::RELATION('1', 3), FST::RELATION('2', 3),
			FST::RELATION('3', 3), FST::RELATION('4', 3), FST::RELATION('5', 3),
			FST::RELATION('6', 3), FST::RELATION('7', 3), FST::RELATION('8', 3),
			FST::RELATION('9', 3), FST::RELATION(':', 3), FST::RELATION(';', 3),
			FST::RELATION('<', 3), FST::RELATION('=', 3), FST::RELATION('>', 3),
			FST::RELATION('?', 3), FST::RELATION('@', 3), FST::RELATION('A', 3),
			FST::RELATION('B', 3), FST::RELATION('C', 3), FST::RELATION('D', 3),
			FST::RELATION('E', 3), FST::RELATION('F', 3), FST::RELATION('G', 3),
			FST::RELATION('H', 3), FST::RELATION('I', 3), FST::RELATION('J', 3),
			FST::RELATION('K', 3), FST::RELATION('L', 3), FST::RELATION('M', 3),
			FST::RELATION('N', 3), FST::RELATION('O', 3), FST::RELATION('P', 3),
			FST::RELATION('Q', 3), FST::RELATION('R', 3), FST::RELATION('S', 3),
			FST::RELATION('T', 3), FST::RELATION('U', 3), FST::RELATION('V', 3),
			FST::RELATION('W', 3), FST::RELATION('X', 3), FST::RELATION('Y', 3),
			FST::RELATION('Z', 3), FST::RELATION('[', 3), FST::RELATION('\\', 2),
			FST::RELATION(']', 3), FST::RELATION('^', 3), FST::RELATION('_', 3),
			FST::RELATION('`', 3), FST::RELATION('a', 3), FST::RELATION('b', 3),
			FST::RELATION('c', 3), FST::RELATION('d', 3), FST::RELATION('e', 3),
			FST::RELATION('f', 3), FST::RELATION('g', 3), FST::RELATION('h', 3),
			FST::RELATION('i', 3), FST::RELATION('j', 3), FST::RELATION('k', 3),
			FST::RELATION('l', 3), FST::RELATION('m', 3), FST::RELATION('n', 3),
			FST::RELATION('o', 3), FST::RELATION('p', 3), FST::RELATION('q', 3),
			FST::RELATION('r', 3), FST::RELATION('s', 3), FST::RELATION('t', 3),
			FST::RELATION('u', 3), FST::RELATION('v', 3), FST::RELATION('w', 3),
			FST::RELATION('x', 3), FST::RELATION('y', 3), FST::RELATION('z', 3),
			FST::RELATION('{', 3), FST::RELATION('|', 3), FST::RELATION('}', 3),
			FST::RELATION('~', 3),

			// Символ 0x7F (DEL)
			FST::RELATION(0x7F, 3),

			// Кириллица Win1251 0x80-0xFF
			FST::RELATION(0x80, 3), // Ђ
			FST::RELATION(0x81, 3), // Ѓ
			FST::RELATION(0x82, 3), // ‚
			FST::RELATION(0x83, 3), // ѓ
			FST::RELATION(0x84, 3), // „
			FST::RELATION(0x85, 3), // …
			FST::RELATION(0x86, 3), // †
			FST::RELATION(0x87, 3), // ‡
			FST::RELATION(0x88, 3), // €
			FST::RELATION(0x89, 3), // ‰
			FST::RELATION(0x8A, 3), // Љ
			FST::RELATION(0x8B, 3), // ‹
			FST::RELATION(0x8C, 3), // Њ
			FST::RELATION(0x8D, 3), // Ќ
			FST::RELATION(0x8E, 3), // Ћ
			FST::RELATION(0x8F, 3), // Џ
			FST::RELATION(0x90, 3), // ђ
			FST::RELATION(0x91, 3), // ‘
			FST::RELATION(0x92, 3), // ’
			FST::RELATION(0x93, 3), // “
			FST::RELATION(0x94, 3), // ”
			FST::RELATION(0x95, 3), // •
			FST::RELATION(0x96, 3), // –
			FST::RELATION(0x97, 3), // —
			FST::RELATION(0x98, 3), // 
			FST::RELATION(0x99, 3), // ™
			FST::RELATION(0x9A, 3), // љ
			FST::RELATION(0x9B, 3), // ›
			FST::RELATION(0x9C, 3), // њ
			FST::RELATION(0x9D, 3), // ќ
			FST::RELATION(0x9E, 3), // ћ
			FST::RELATION(0x9F, 3), // џ
			FST::RELATION(0xA0, 3), // NO-BREAK SPACE
			FST::RELATION(0xA1, 3), // Ў
			FST::RELATION(0xA2, 3), // ў
			FST::RELATION(0xA3, 3), // Ј
			FST::RELATION(0xA4, 3), // ¤
			FST::RELATION(0xA5, 3), // Ґ
			FST::RELATION(0xA6, 3), // ¦
			FST::RELATION(0xA7, 3), // §
			FST::RELATION(0xA8, 3), // Ё
			FST::RELATION(0xA9, 3), // ©
			FST::RELATION(0xAA, 3), // Є
			FST::RELATION(0xAB, 3), // «
			FST::RELATION(0xAC, 3), // ¬
			FST::RELATION(0xAD, 3), // SHY
			FST::RELATION(0xAE, 3), // ®
			FST::RELATION(0xAF, 3), // Ї
			FST::RELATION(0xB0, 3), // °
			FST::RELATION(0xB1, 3), // ±
			FST::RELATION(0xB2, 3), // І
			FST::RELATION(0xB3, 3), // і
			FST::RELATION(0xB4, 3), // ґ
			FST::RELATION(0xB5, 3), // µ
			FST::RELATION(0xB6, 3), // ¶
			FST::RELATION(0xB7, 3), // ·
			FST::RELATION(0xB8, 3), // ё
			FST::RELATION(0xB9, 3), // №
			FST::RELATION(0xBA, 3), // є
			FST::RELATION(0xBB, 3), // »
			FST::RELATION(0xBC, 3), // ј
			FST::RELATION(0xBD, 3), // Ѕ
			FST::RELATION(0xBE, 3), // ѕ
			FST::RELATION(0xBF, 3), // ї
			FST::RELATION(0xC0, 3), // А
			FST::RELATION(0xC1, 3), // Б
			FST::RELATION(0xC2, 3), // В
			FST::RELATION(0xC3, 3), // Г
			FST::RELATION(0xC4, 3), // Д
			FST::RELATION(0xC5, 3), // Е
			FST::RELATION(0xC6, 3), // Ж
			FST::RELATION(0xC7, 3), // З
			FST::RELATION(0xC8, 3), // И
			FST::RELATION(0xC9, 3), // Й
			FST::RELATION(0xCA, 3), // К
			FST::RELATION(0xCB, 3), // Л
			FST::RELATION(0xCC, 3), // М
			FST::RELATION(0xCD, 3), // Н
			FST::RELATION(0xCE, 3), // О
			FST::RELATION(0xCF, 3), // П
			FST::RELATION(0xD0, 3), // Р
			FST::RELATION(0xD1, 3), // С
			FST::RELATION(0xD2, 3), // Т
			FST::RELATION(0xD3, 3), // У
			FST::RELATION(0xD4, 3), // Ф
			FST::RELATION(0xD5, 3), // Х
			FST::RELATION(0xD6, 3), // Ц
			FST::RELATION(0xD7, 3), // Ч
			FST::RELATION(0xD8, 3), // Ш
			FST::RELATION(0xD9, 3), // Щ
			FST::RELATION(0xDA, 3), // Ъ
			FST::RELATION(0xDB, 3), // Ы
			FST::RELATION(0xDC, 3), // Ь
			FST::RELATION(0xDD, 3), // Э
			FST::RELATION(0xDE, 3), // Ю
			FST::RELATION(0xDF, 3), // Я
			FST::RELATION(0xE0, 3), // а
			FST::RELATION(0xE1, 3), // б
			FST::RELATION(0xE2, 3), // в
			FST::RELATION(0xE3, 3), // г
			FST::RELATION(0xE4, 3), // д
			FST::RELATION(0xE5, 3), // е
			FST::RELATION(0xE6, 3), // ж
			FST::RELATION(0xE7, 3), // з
			FST::RELATION(0xE8, 3), // и
			FST::RELATION(0xE9, 3), // й
			FST::RELATION(0xEA, 3), // к
			FST::RELATION(0xEB, 3), // л
			FST::RELATION(0xEC, 3), // м
			FST::RELATION(0xED, 3), // н
			FST::RELATION(0xEE, 3), // о
			FST::RELATION(0xEF, 3), // п
			FST::RELATION(0xF0, 3), // р
			FST::RELATION(0xF1, 3), // с
			FST::RELATION(0xF2, 3), // т
			FST::RELATION(0xF3, 3), // у
			FST::RELATION(0xF4, 3), // ф
			FST::RELATION(0xF5, 3), // х
			FST::RELATION(0xF6, 3), // ц
			FST::RELATION(0xF7, 3), // ч
			FST::RELATION(0xF8, 3), // ш
			FST::RELATION(0xF9, 3), // щ
			FST::RELATION(0xFA, 3), // ъ
			FST::RELATION(0xFB, 3), // ы
			FST::RELATION(0xFC, 3), // ь
			FST::RELATION(0xFD, 3), // э
			FST::RELATION(0xFE, 3), // ю
			FST::RELATION(0xFF, 3)  // я
		),
		// Состояние 2: экранированный символ после '\\' -> 3
		FST::NODE(6,
			FST::RELATION('\'', 3),
			FST::RELATION('\\', 3),
			FST::RELATION('n', 3),
			FST::RELATION('t', 3),
			FST::RELATION('r', 3),
			FST::RELATION('0', 3)
		),
		// Состояние 3: закрывающая кавычка ' -> конечное 4
		FST::NODE(1, FST::RELATION('\'', 4)),
		FST::NODE()
	);



	const FST::FST STRING_LITERAL = FST::FST(
		"", 4,
		FST::NODE(1, FST::RELATION('\'', 1)),
		FST::NODE(256,
			// Символы 0x01-0x1F (управляющие)
			FST::RELATION(0x01, 1), FST::RELATION(0x02, 1), FST::RELATION(0x03, 1),
			FST::RELATION(0x04, 1), FST::RELATION(0x05, 1), FST::RELATION(0x06, 1),
			FST::RELATION(0x07, 1), FST::RELATION(0x08, 1), FST::RELATION(0x09, 1),
			FST::RELATION(0x0A, 1), FST::RELATION(0x0B, 1), FST::RELATION(0x0C, 1),
			FST::RELATION(0x0D, 1), FST::RELATION(0x0E, 1), FST::RELATION(0x0F, 1),
			FST::RELATION(0x10, 1), FST::RELATION(0x11, 1), FST::RELATION(0x12, 1),
			FST::RELATION(0x13, 1), FST::RELATION(0x14, 1), FST::RELATION(0x15, 1),
			FST::RELATION(0x16, 1), FST::RELATION(0x17, 1), FST::RELATION(0x18, 1),
			FST::RELATION(0x19, 1), FST::RELATION(0x1A, 1), FST::RELATION(0x1B, 1),
			FST::RELATION(0x1C, 1), FST::RELATION(0x1D, 1), FST::RELATION(0x1E, 1),
			FST::RELATION(0x1F, 1),

			// Печатные символы 0x20-0x7E
			FST::RELATION(' ', 1), FST::RELATION('!', 1), FST::RELATION('"', 1),
			FST::RELATION('#', 1), FST::RELATION('$', 1), FST::RELATION('%', 1),
			FST::RELATION('&', 1), FST::RELATION('(', 1), FST::RELATION(')', 1),
			FST::RELATION('*', 1), FST::RELATION('+', 1), FST::RELATION(',', 1),
			FST::RELATION('-', 1), FST::RELATION('.', 1), FST::RELATION('/', 1),
			FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1),
			FST::RELATION('3', 1), FST::RELATION('4', 1), FST::RELATION('5', 1),
			FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1),
			FST::RELATION('9', 1), FST::RELATION(':', 1), FST::RELATION(';', 1),
			FST::RELATION('<', 1), FST::RELATION('=', 1), FST::RELATION('>', 1),
			FST::RELATION('?', 1), FST::RELATION('@', 1), FST::RELATION('A', 1),
			FST::RELATION('B', 1), FST::RELATION('C', 1), FST::RELATION('D', 1),
			FST::RELATION('E', 1), FST::RELATION('F', 1), FST::RELATION('G', 1),
			FST::RELATION('H', 1), FST::RELATION('I', 1), FST::RELATION('J', 1),
			FST::RELATION('K', 1), FST::RELATION('L', 1), FST::RELATION('M', 1),
			FST::RELATION('N', 1), FST::RELATION('O', 1), FST::RELATION('P', 1),
			FST::RELATION('Q', 1), FST::RELATION('R', 1), FST::RELATION('S', 1),
			FST::RELATION('T', 1), FST::RELATION('U', 1), FST::RELATION('V', 1),
			FST::RELATION('W', 1), FST::RELATION('X', 1), FST::RELATION('Y', 1),
			FST::RELATION('Z', 1), FST::RELATION('[', 1), FST::RELATION('\\', 2),
			FST::RELATION(']', 1), FST::RELATION('^', 1), FST::RELATION('_', 1),
			FST::RELATION('`', 1), FST::RELATION('a', 1), FST::RELATION('b', 1),
			FST::RELATION('c', 1), FST::RELATION('d', 1), FST::RELATION('e', 1),
			FST::RELATION('f', 1), FST::RELATION('g', 1), FST::RELATION('h', 1),
			FST::RELATION('i', 1), FST::RELATION('j', 1), FST::RELATION('k', 1),
			FST::RELATION('l', 1), FST::RELATION('m', 1), FST::RELATION('n', 1),
			FST::RELATION('o', 1), FST::RELATION('p', 1), FST::RELATION('q', 1),
			FST::RELATION('r', 1), FST::RELATION('s', 1), FST::RELATION('t', 1),
			FST::RELATION('u', 1), FST::RELATION('v', 1), FST::RELATION('w', 1),
			FST::RELATION('x', 1), FST::RELATION('y', 1), FST::RELATION('z', 1),
			FST::RELATION('{', 1), FST::RELATION('|', 1), FST::RELATION('}', 1),
			FST::RELATION('~', 1),

			// Символ 0x7F (DEL)
			FST::RELATION(0x7F, 1),

			// Кириллица Win1251 0x80-0xFF
			FST::RELATION(0x80, 1), // Ђ
			FST::RELATION(0x81, 1), // Ѓ
			FST::RELATION(0x82, 1), // ‚
			FST::RELATION(0x83, 1), // ѓ
			FST::RELATION(0x84, 1), // „
			FST::RELATION(0x85, 1), // …
			FST::RELATION(0x86, 1), // †
			FST::RELATION(0x87, 1), // ‡
			FST::RELATION(0x88, 1), // €
			FST::RELATION(0x89, 1), // ‰
			FST::RELATION(0x8A, 1), // Љ
			FST::RELATION(0x8B, 1), // ‹
			FST::RELATION(0x8C, 1), // Њ
			FST::RELATION(0x8D, 1), // Ќ
			FST::RELATION(0x8E, 1), // Ћ
			FST::RELATION(0x8F, 1), // Џ
			FST::RELATION(0x90, 1), // ђ
			FST::RELATION(0x91, 1), // ‘
			FST::RELATION(0x92, 1), // ’
			FST::RELATION(0x93, 1), // “
			FST::RELATION(0x94, 1), // ”
			FST::RELATION(0x95, 1), // •
			FST::RELATION(0x96, 1), // –
			FST::RELATION(0x97, 1), // —
			FST::RELATION(0x98, 1), // 
			FST::RELATION(0x99, 1), // ™
			FST::RELATION(0x9A, 1), // љ
			FST::RELATION(0x9B, 1), // ›
			FST::RELATION(0x9C, 1), // њ
			FST::RELATION(0x9D, 1), // ќ
			FST::RELATION(0x9E, 1), // ћ
			FST::RELATION(0x9F, 1), // џ
			FST::RELATION(0xA0, 1), // NO-BREAK SPACE
			FST::RELATION(0xA1, 1), // Ў
			FST::RELATION(0xA2, 1), // ў
			FST::RELATION(0xA3, 1), // Ј
			FST::RELATION(0xA4, 1), // ¤
			FST::RELATION(0xA5, 1), // Ґ
			FST::RELATION(0xA6, 1), // ¦
			FST::RELATION(0xA7, 1), // §
			FST::RELATION(0xA8, 1), // Ё
			FST::RELATION(0xA9, 1), // ©
			FST::RELATION(0xAA, 1), // Є
			FST::RELATION(0xAB, 1), // «
			FST::RELATION(0xAC, 1), // ¬
			FST::RELATION(0xAD, 1), // SHY
			FST::RELATION(0xAE, 1), // ®
			FST::RELATION(0xAF, 1), // Ї
			FST::RELATION(0xB0, 1), // °
			FST::RELATION(0xB1, 1), // ±
			FST::RELATION(0xB2, 1), // І
			FST::RELATION(0xB3, 1), // і
			FST::RELATION(0xB4, 1), // ґ
			FST::RELATION(0xB5, 1), // µ
			FST::RELATION(0xB6, 1), // ¶
			FST::RELATION(0xB7, 1), // ·
			FST::RELATION(0xB8, 1), // ё
			FST::RELATION(0xB9, 1), // №
			FST::RELATION(0xBA, 1), // є
			FST::RELATION(0xBB, 1), // »
			FST::RELATION(0xBC, 1), // ј
			FST::RELATION(0xBD, 1), // Ѕ
			FST::RELATION(0xBE, 1), // ѕ
			FST::RELATION(0xBF, 1), // ї
			FST::RELATION(0xC0, 1), // А
			FST::RELATION(0xC1, 1), // Б
			FST::RELATION(0xC2, 1), // В
			FST::RELATION(0xC3, 1), // Г
			FST::RELATION(0xC4, 1), // Д
			FST::RELATION(0xC5, 1), // Е
			FST::RELATION(0xC6, 1), // Ж
			FST::RELATION(0xC7, 1), // З
			FST::RELATION(0xC8, 1), // И
			FST::RELATION(0xC9, 1), // Й
			FST::RELATION(0xCA, 1), // К
			FST::RELATION(0xCB, 1), // Л
			FST::RELATION(0xCC, 1), // М
			FST::RELATION(0xCD, 1), // Н
			FST::RELATION(0xCE, 1), // О
			FST::RELATION(0xCF, 1), // П
			FST::RELATION(0xD0, 1), // Р
			FST::RELATION(0xD1, 1), // С
			FST::RELATION(0xD2, 1), // Т
			FST::RELATION(0xD3, 1), // У
			FST::RELATION(0xD4, 1), // Ф
			FST::RELATION(0xD5, 1), // Х
			FST::RELATION(0xD6, 1), // Ц
			FST::RELATION(0xD7, 1), // Ч
			FST::RELATION(0xD8, 1), // Ш
			FST::RELATION(0xD9, 1), // Щ
			FST::RELATION(0xDA, 1), // Ъ
			FST::RELATION(0xDB, 1), // Ы
			FST::RELATION(0xDC, 1), // Ь
			FST::RELATION(0xDD, 1), // Э
			FST::RELATION(0xDE, 1), // Ю
			FST::RELATION(0xDF, 1), // Я
			FST::RELATION(0xE0, 1), // а
			FST::RELATION(0xE1, 1), // б
			FST::RELATION(0xE2, 1), // в
			FST::RELATION(0xE3, 1), // г
			FST::RELATION(0xE4, 1), // д
			FST::RELATION(0xE5, 1), // е
			FST::RELATION(0xE6, 1), // ж
			FST::RELATION(0xE7, 1), // з
			FST::RELATION(0xE8, 1), // и
			FST::RELATION(0xE9, 1), // й
			FST::RELATION(0xEA, 1), // к
			FST::RELATION(0xEB, 1), // л
			FST::RELATION(0xEC, 1), // м
			FST::RELATION(0xED, 1), // н
			FST::RELATION(0xEE, 1), // о
			FST::RELATION(0xEF, 1), // п
			FST::RELATION(0xF0, 1), // р
			FST::RELATION(0xF1, 1), // с
			FST::RELATION(0xF2, 1), // т
			FST::RELATION(0xF3, 1), // у
			FST::RELATION(0xF4, 1), // ф
			FST::RELATION(0xF5, 1), // х
			FST::RELATION(0xF6, 1), // ц
			FST::RELATION(0xF7, 1), // ч
			FST::RELATION(0xF8, 1), // ш
			FST::RELATION(0xF9, 1), // щ
			FST::RELATION(0xFA, 1), // ъ
			FST::RELATION(0xFB, 1), // ы
			FST::RELATION(0xFC, 1), // ь
			FST::RELATION(0xFD, 1), // э
			FST::RELATION(0xFE, 1), // ю
			FST::RELATION(0xFF, 1), // я

			FST::RELATION('\'', 3)
		),
		// Состояние 2: экранированный символ после '\\' -> возвращаемся в 1
		FST::NODE(6,
			FST::RELATION('\'', 1),
			FST::RELATION('\\', 1),
			FST::RELATION('n', 1),
			FST::RELATION('t', 1),
			FST::RELATION('r', 1),
			FST::RELATION('0', 1)
		),
		FST::NODE()
	);



	// ========== ОПЕРАТОРЫ И РАЗДЕЛИТЕЛИ ==========

	const FST::FST SEMICOLON = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION(';', 1)),
		FST::NODE()
	);

	const FST::FST COMMA = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION(',', 1)),
		FST::NODE()
	);

	const FST::FST COLON = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION(':', 1)),
		FST::NODE()
	);

	const FST::FST LEFTPAREN = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('(', 1)),
		FST::NODE()
	);

	const FST::FST RIGHTPAREN = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION(')', 1)),
		FST::NODE()
	);

	const FST::FST LEFTBRACE = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('{', 1)),
		FST::NODE()
	);

	const FST::FST RIGHTBRACE = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('}', 1)),
		FST::NODE()
	);

	const FST::FST ASSIGN = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('=', 1)),
		FST::NODE()
	);

	const FST::FST PLUS = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('+', 1)),
		FST::NODE()
	);

	const FST::FST MINUS = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('-', 1)),
		FST::NODE()
	);

	const FST::FST STAR = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('*', 1)),
		FST::NODE()
	);

	const FST::FST SLASH = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('/', 1)),
		FST::NODE()
	);

	// Операторы сравнения: ==, !=, <=, >=, <, > -> код 'c'
	const FST::FST COMP_OPERATOR = FST::FST(
		"", 3,
		FST::NODE(6,
			FST::RELATION('=', 1),
			FST::RELATION('!', 1),
			FST::RELATION('<', 1), FST::RELATION('<', 2),
			FST::RELATION('>', 1), FST::RELATION('>', 2)
		),
		FST::NODE(1, FST::RELATION('=', 2)),
		FST::NODE()
	);

	// Побитовые операции: &&, ||, ~
	const FST::FST BIT_AND = FST::FST(
		"", 3,
		FST::NODE(1, FST::RELATION('&', 1)),
		FST::NODE(1, FST::RELATION('&', 2)),
		FST::NODE()
	);

	const FST::FST BIT_OR = FST::FST(
		"", 3,
		FST::NODE(1, FST::RELATION('|', 1)),
		FST::NODE(1, FST::RELATION('|', 2)),
		FST::NODE()
	);


	const FST::FST BIT_NOT = FST::FST(
		"", 2,
		FST::NODE(1, FST::RELATION('~', 1)),
		FST::NODE()
	);
}