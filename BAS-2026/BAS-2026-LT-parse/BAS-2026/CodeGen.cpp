#include "stdafx.h"
#include "CodeGen.h"
#include <sstream>
#include <utility>

namespace CodeGen {

	Generator::Generator(const LT::LexTable& lt, const IT::IdTable& it, Out::OUT& out)
		: lt_(lt), it_(it), out_(out), labelCounter_(0) {
	}

	// Генерация уникальных меток для ветвлений, циклов и точек выхода из функций
	std::string Generator::NewLabel(const std::string& prefix) {
		return prefix + "_" + std::to_string(++labelCounter_);
	}

	// Формирование уникального имени переменной/литерала в MASM (с индексом из IT для исключения коллизий)
	std::string Generator::GetMasmVarName(int idxTI) const {
		if (idxTI < 0 || idxTI >= it_.size) return "INVALID_VAR";
		return std::string("V_") + it_.table[idxTI].id + "_" + std::to_string(idxTI);
	}

	// Формирование имени функции в MASM:
	// - для main -> "main"
	// - для библиотечных функций (idxfirstLE == -1) -> декорированное имя _bas_<ret>_<name>_<params>
	// - для пользовательских функций -> F_<name>_<idxTI>
	std::string Generator::GetMasmFuncName(int idxTI) const {
		if (idxTI == MAIN_SCOPE) return "main";
		if (idxTI < 0 || idxTI >= it_.size) return "INVALID_FUNC";

		const IT::Entry& entry = it_.table[idxTI];
		if (entry.idxfirstLE == -1) {
			auto typeChar = [](IT::IDDATATYPE dt) -> char {
				if (dt == IT::SHORT) return 's';
				if (dt == IT::CHAR)  return 'c';
				if (dt == IT::STR)   return 't';
				return 's';
				};

			std::string mangled = "_bas_";
			mangled += typeChar(entry.iddatatype);
			mangled += '_';
			mangled += entry.id;
			for (int p = 0; p < entry.func_meta.n_params; ++p) {
				mangled += '_';
				mangled += typeChar(entry.func_meta.params_types[p]);
			}
			return mangled;
		}
		return std::string("F_") + entry.id + "_" + std::to_string(idxTI);
	}

	// Поиск парной закрывающей круглой скобки с учётом вложенности
	int Generator::FindCloseParen(int openPos, int limit) const {
		int depth = 0;
		for (int i = openPos; i < limit; ++i) {
			if (lt_.table[i].lexema[0] == LEX_LEFTHESIS) depth++;
			else if (lt_.table[i].lexema[0] == LEX_RIGHTHESIS) {
				if (--depth == 0) return i;
			}
		}
		return limit;
	}

	// Поиск конца текущего оператора (точки с запятой)
	int Generator::FindSemicolon(int pos) const {
		while (pos < lt_.size && lt_.table[pos].lexema[0] != LEX_SEMICOLON) pos++;
		return pos;
	}

	// Определение результирующего типа выражения (для выбора формата вывода в print и типа возврата в return)
	IT::IDDATATYPE Generator::GetExprType(int from, int to) const {
		while (from < to && lt_.table[from].lexema[0] == LEX_LEFTHESIS &&
			FindCloseParen(from, to) == to - 1) {
			from++;
			to--;
		}
		if (from >= to) return IT::SHORT;

		// Если в выражении есть любая арифметическая, побитовая или сравнительная операция -> результат всегда SHORT
		int depth = 0;
		for (int i = from; i < to; ++i) {
			char c = lt_.table[i].lexema[0];
			if (c == LEX_LEFTHESIS) depth++;
			else if (c == LEX_RIGHTHESIS) depth--;
			else if (depth == 0 && (c == LEX_PLUS || c == LEX_MINUS || c == LEX_STAR ||
				c == LEX_DIRSLASH || c == LEX_BIT_AND || c == LEX_BIT_OR ||
				c == LEX_BIT_NOT || c == LEX_COMP)) {
				return IT::SHORT;
			}
		}

		// Иначе это одиночный идентификатор, литерал или вызов функции -> берём его тип из таблицы идентификаторов
		char first = lt_.table[from].lexema[0];
		if (first == LEX_ID || first == LEX_LITERAL) {
			int idxTI = lt_.table[from].idxTI;
			if (idxTI >= 0 && idxTI < it_.size) {
				return it_.table[idxTI].iddatatype;
			}
		}
		return IT::SHORT;
	}

	// Главный конвейер генерации MASM-файла: Заголовок -> Данные -> Код
	void Generator::Generate() {
		EmitHeader();
		EmitDataSection();
		EmitCodeSection();
	}

	// Секция заголовка: модель памяти, системные библиотеки и прототипы внешних функций
	void Generator::EmitHeader() {
		std::ostringstream ss;
		ss << ".586\n"
			<< ".model flat, stdcall\n"
			<< "includelib kernel32.lib     ; Системное API Windows (завершение процесса, кодировка консоли)\n"
			<< "includelib msvcrt.lib       ; Стандартная библиотека C (безопасный ввод-вывод и работа с памятью)\n";

		// Автоматически подключаем пользовательские библиотеки из директив import 'путь';
		for (int i = 0; i + 2 < lt_.size; ++i) {
			if (lt_.table[i].lexema[0] == LEX_IMPORT &&
				lt_.table[i + 1].lexema[0] == LEX_LITERAL &&
				lt_.table[i + 2].lexema[0] == LEX_SEMICOLON) {

				int litIdx = lt_.table[i + 1].idxTI;
				if (litIdx >= 0 && litIdx < it_.size && it_.table[litIdx].iddatatype == IT::STR) {
					std::string libPath(it_.table[litIdx].value.vstr.str,
						static_cast<unsigned char>(it_.table[litIdx].value.vstr.len));
					if (libPath.find('.') == std::string::npos) {
						libPath += ".lib";
					}
					ss << "includelib \"" << libPath << "\"\n";
				}
				i += 2;
			}
		}

		// Прототипы функций из kernel32.lib (соглашение stdcall по умолчанию):
		// - ExitProcess: корректно завершает процесс с кодом возврата (в конце main и при делении на ноль)
		// - SetConsoleCP / SetConsoleOutputCP: переключают консоль на CP1251 для поддержки кириллицы
		ss << "\n; --- Функции kernel32.lib (управление процессом и консолью) ---\n"
			<< "ExitProcess PROTO :DWORD            ; Завершение программы с кодом возврата\n"
			<< "SetConsoleCP PROTO :DWORD           ; Установка кодовой страницы ввода (1251)\n"
			<< "SetConsoleOutputCP PROTO :DWORD     ; Установка кодовой страницы вывода (1251)\n\n";

		// Прототипы функций из msvcrt.lib (обязательно PROTO C, так как в C используется соглашение cdecl):
		// - printf: используется в операторе print для форматированного вывода short, char и string
		// - fgets: используется в операторе get для чтения всей строки до '\n' (очищает буфер от мусора)
		// - sscanf: используется в операторе get для извлечения числа short из строки, прочитанной через fgets
		// - malloc: используется в операторе get для выделения динамического буфера (256 байт) под вводимую строку
		// - __acrt_iob_func: возвращает указатель на стандартный поток ввода stdin (при вызове с аргументом 0)
		ss << "; --- Функции msvcrt.lib (соглашение C / cdecl для ввода-вывода и памяти) ---\n"
			<< "printf PROTO C :VARARG              ; Форматированный вывод в консоль (оператор print)\n"
			<< "fgets  PROTO C :DWORD, :DWORD, :DWORD ; Чтение всей строки до Enter в буфер (очистка буфера в get)\n"
			<< "sscanf PROTO C :VARARG              ; Парсинг числа short из прочитанного буфера в get\n"
			<< "malloc PROTO C :DWORD               ; Выделение 256 байт памяти под строку при вводе get\n"
			<< "__acrt_iob_func PROTO C :DWORD      ; Получение дескриптора потока stdin (вызов с 0)\n\n";

		// Автоматически генерируем PROTO для всех функций из подключённых библиотек (import)
		ss << "; --- Внешние функции из импортированных библиотек ---\n";
		for (int i = 0; i < it_.size; ++i) {
			const IT::Entry& entry = it_.table[i];
			if (entry.idtype == IT::F && entry.idxfirstLE == -1) {
				ss << GetMasmFuncName(i) << " PROTO";
				for (int p = 0; p < entry.func_meta.n_params; ++p) {
					ss << (p == 0 ? " " : ", ");
					ss << (entry.func_meta.params_types[p] == IT::SHORT ? ":SDWORD" : ":DWORD");
				}
				ss << "\n";
			}
		}
		ss << "\n";

		Out::WriteString(out_, ss.str());
	}

	// Секции констант (.const) и глобальных данных (.data)
	void Generator::EmitDataSection() {
		std::ostringstream ss;

		ss << ".const\n";
		ss << "    EMPTY_STR BYTE 0\n";
		ss << "    fmt_out_s BYTE \"%hd\", 10, 0     ; Формат вывода short (printf)\n";
		ss << "    fmt_out_c BYTE \"%c\", 10, 0      ; Формат вывода char (printf)\n";
		ss << "    fmt_out_t BYTE \"%s\", 10, 0      ; Формат вывода string (printf)\n";
		ss << "    fmt_in_s  BYTE \"%hd\", 0         ; Формат разбора short из строки (sscanf)\n";

		// Выгружаем все литералы из таблицы идентификаторов в .const
		for (int i = 0; i < it_.size; ++i) {
			const IT::Entry& entry = it_.table[i];
			if (entry.idtype != IT::L) continue;

			std::string masmName = GetMasmVarName(i);
			if (entry.iddatatype == IT::SHORT) {
				ss << "    " << masmName << " SDWORD " << entry.value.vshort << "\n";
			}
			else if (entry.iddatatype == IT::CHAR) {
				ss << "    " << masmName << " DWORD "
					<< static_cast<int>(static_cast<unsigned char>(entry.value.vchar)) << "\n";
			}
			else if (entry.iddatatype == IT::STR) {
				unsigned char ulen = static_cast<unsigned char>(entry.value.vstr.len);
				ss << "    " << masmName << "_RAW BYTE ";
				if (ulen == 0) {
					ss << "0\n";
				}
				else {
					for (unsigned int j = 0; j < ulen; ++j) {
						if (j > 0) ss << ", ";
						ss << static_cast<int>(static_cast<unsigned char>(entry.value.vstr.str[j]));
					}
					ss << ", 0\n";
				}
				ss << "    " << masmName << " DWORD OFFSET " << masmName << "_RAW\n";
			}
		}

		ss << "\n.data\n";
		// Выгружаем переменные главной функции main (переменные функций scope >= 0 размещаются в стеке через LOCAL)
		for (int i = 0; i < it_.size; ++i) {
			const IT::Entry& entry = it_.table[i];
			if (entry.idtype != IT::V && entry.idtype != IT::P) continue;
			if (entry.scope >= 0) continue;

			std::string masmName = GetMasmVarName(i);
			if (entry.iddatatype == IT::SHORT) {
				ss << "    " << masmName << " SDWORD 0\n";
			}
			else if (entry.iddatatype == IT::CHAR) {
				ss << "    " << masmName << " DWORD 0\n";
			}
			else if (entry.iddatatype == IT::STR) {
				ss << "    " << masmName << " DWORD OFFSET EMPTY_STR\n";
			}
		}

		ss << "\n";
		Out::WriteString(out_, ss.str());
	}

	// Секция кода (.code): сначала пользовательские функции, затем точка входа main и обработчик деления на 0
	void Generator::EmitCodeSection() {
		Out::WriteString(out_, ".code\n\n");

		// 1. Генерация всех пользовательских функций
		int i = 0;
		while (i < lt_.size) {
			char lex = lt_.table[i].lexema[0];
			if (lex == LEX_SHORT && i + 2 < lt_.size && lt_.table[i + 1].lexema[0] == LEX_FUNCTION) {
				EmitFunction(i, false);
			}
			else if (lex == LEX_MAIN) {
				int closeBody = i + 1;
				int depth = 0;
				while (closeBody < lt_.size) {
					if (lt_.table[closeBody].lexema[0] == LEX_LEFTBRACE) depth++;
					else if (lt_.table[closeBody].lexema[0] == LEX_RIGHTBRACE && --depth == 0) break;
					closeBody++;
				}
				i = closeBody + 1;
			}
			else {
				i++;
			}
		}
		// 2. Генерация главной функции main
		i = 0;
		while (i < lt_.size) {
			if (lt_.table[i].lexema[0] == LEX_MAIN) {
				EmitFunction(i, true);
				break;
			}
			i++;
		}
		// 3. Аварийный выход при делении на ноль во время выполнения
		Out::WriteString(out_, "RUNTIME_DIV_ZERO:\n    push -1\n    call ExitProcess\n\nend main\n");
	}
	// Генерация тела функции или main
	void Generator::EmitFunction(int& pos, bool isMain) {
		std::ostringstream ss;
		std::string funcName = "main";
		std::string exitLabel;
		if (isMain) {
			exitLabel = NewLabel("EXIT_main");
			ss << "main PROC\n"
				<< "    push 1251\n"
				<< "    call SetConsoleCP\n"
				<< "    push 1251\n"
				<< "    call SetConsoleOutputCP\n\n";
			pos++;
		}
		else {
			int funcIdxTI = lt_.table[pos + 2].idxTI;
			funcName = GetMasmFuncName(funcIdxTI);
			exitLabel = NewLabel("EXIT_" + funcName);
			int openParen = pos + 3;
			int closeParen = FindCloseParen(openParen, lt_.size);
			std::vector<int> paramIdxTI;
			for (int k = openParen + 1; k < closeParen; ++k) {
				if (lt_.table[k].lexema[0] == LEX_ID) {
					paramIdxTI.push_back(lt_.table[k].idxTI);
				}
			}
			ss << funcName << " PROC";
			for (size_t p = 0; p < paramIdxTI.size(); ++p) {
				ss << (p == 0 ? " " : ", ") << "P_ARG_" << p << ":SDWORD";
			}
			ss << "\n";
			// Выделяем стековый кадр (LOCAL) для параметров и локальных переменных (поддержка рекурсии)
			for (int k = 0; k < it_.size; ++k) {
				const IT::Entry& localEntry = it_.table[k];
				if (localEntry.scope == funcIdxTI && (localEntry.idtype == IT::V || localEntry.idtype == IT::P)) {
					std::string masmType = (localEntry.iddatatype == IT::SHORT) ? "SDWORD" : "DWORD";
					ss << "    LOCAL " << GetMasmVarName(k) << ":" << masmType << "\n";
				}
			}
			ss << "\n";
			// Копируем переданные аргументы в локальные слоты функции
			for (size_t p = 0; p < paramIdxTI.size(); ++p) {
				ss << "    mov eax, P_ARG_" << p << "\n"
					<< "    mov " << GetMasmVarName(paramIdxTI[p]) << ", eax\n";
			}
			// Инициализируем локальные переменные функции (строки -> EMPTY_STR, числа -> 0)
			for (int k = 0; k < it_.size; ++k) {
				const IT::Entry& localEntry = it_.table[k];
				if (localEntry.scope == funcIdxTI && localEntry.idtype == IT::V) {
					if (localEntry.iddatatype == IT::STR) {
						ss << "    mov " << GetMasmVarName(k) << ", OFFSET EMPTY_STR\n";
					}
					else {
						ss << "    mov " << GetMasmVarName(k) << ", 0\n";
					}
				}
			}
			ss << "\n";
			pos = closeParen + 1;
		}
		Out::WriteString(out_, ss.str());
		if (pos < lt_.size && lt_.table[pos].lexema[0] == LEX_LEFTBRACE) {
			pos++;
		}
		int braceDepth = 1;
		std::vector<LoopLabels> loopStack;
		while (pos < lt_.size && braceDepth > 0) {
			char lex = lt_.table[pos].lexema[0];
			if (lex == LEX_LEFTBRACE) {
				braceDepth++;
				pos++;
			}
			else if (lex == LEX_RIGHTBRACE) {
				if (!loopStack.empty() && loopStack.back().braceDepth == braceDepth) {
					std::ostringstream loopEndSs;
					loopEndSs << "    jmp " << loopStack.back().startLabel << "\n"
						<< loopStack.back().endLabel << ":\n";
					Out::WriteString(out_, loopEndSs.str());
					loopStack.pop_back();
				}
				braceDepth--;
				pos++;
			}
			else if (lex == LEX_SEMICOLON) {
				pos++;
			}
			else if (lex == LEX_SHORT) {
				pos = FindSemicolon(pos + 1) + 1;
			}
			// Оператор ввода: get a;
			// 1) Выделяем буфер 256 байт (malloc)
			// 2) Читаем всю строку до '\n' через fgets(buf, 256, stdin), чтобы не оставлять мусор в потоке
			// 3) Отрезаем символы '\r' (13) и '\n' (10)
			// 4) Извлекаем значение нужного типа (sscanf "%hd" для short, первый байт для char, указатель для string)
			else if (lex == LEX_GET) {
				int varIdxTI = lt_.table[pos + 1].idxTI;
				IT::IDDATATYPE dt = it_.table[varIdxTI].iddatatype;
				std::string varName = GetMasmVarName(varIdxTI);
				std::string trimLoop = NewLabel("TRIM_LOOP");
				std::string trimDone = NewLabel("TRIM_DONE");
				std::ostringstream inpSs;
				inpSs << "    push 256\n"
					<< "    call malloc\n"
					<< "    add esp, 4\n"
					<< "    mov BYTE PTR [eax], 0\n"
					<< "    mov esi, eax\n"
					<< "    push 0\n"
					<< "    call __acrt_iob_func\n"
					<< "    add esp, 4\n"
					<< "    push eax\n"
					<< "    push 256\n"
					<< "    push esi\n"
					<< "    call fgets\n"
					<< "    add esp, 12\n"
					<< "    mov edi, esi\n"
					<< trimLoop << ":\n"
					<< "    mov al, [edi]\n"
					<< "    test al, al\n"
					<< "    jz " << trimDone << "\n"
					<< "    cmp al, 13\n"
					<< "    je zero" << trimLoop << "\n"
					<< "    cmp al, 10\n"
					<< "    je zero" << trimLoop << "\n"
					<< "    inc edi\n"
					<< "    jmp " << trimLoop << "\n"
					<< "zero" << trimLoop << ":\n"
					<< "    mov BYTE PTR [edi], 0\n"
					<< trimDone << ":\n";
				if (dt == IT::SHORT) {
					inpSs << "    mov " << varName << ", 0\n"
						<< "    lea eax, " << varName << "\n"
						<< "    push eax\n"
						<< "    push OFFSET fmt_in_s\n"
						<< "    push esi\n"
						<< "    call sscanf\n"
						<< "    add esp, 12\n"
						<< "    movsx eax, WORD PTR " << varName << "\n"
						<< "    mov " << varName << ", eax\n";
				}
				else if (dt == IT::CHAR) {
					inpSs << "    movzx eax, BYTE PTR [esi]\n"
						<< "    mov " << varName << ", eax\n";
				}
				else if (dt == IT::STR) {
					inpSs << "    mov " << varName << ", esi\n";
				}
				Out::WriteString(out_, inpSs.str());
				pos = FindSemicolon(pos + 1) + 1;
			}
			// Оператор вывода: print E; (вызов printf из msvcrt.lib с очисткой 8 байт стека)
			else if (lex == LEX_PRINT) {
				int semi = FindSemicolon(pos + 1);
				IT::IDDATATYPE exprType = GetExprType(pos + 1, semi);
				EmitExpr(pos + 1, semi);
				std::ostringstream prnSs;
				prnSs << "    push eax\n";
				if (exprType == IT::SHORT) prnSs << "    push OFFSET fmt_out_s\n";
				else if (exprType == IT::CHAR) prnSs << "    push OFFSET fmt_out_c\n";
				else if (exprType == IT::STR) prnSs << "    push OFFSET fmt_out_t\n";
				prnSs << "    call printf\n"
					<< "    add esp, 8\n";
				Out::WriteString(out_, prnSs.str());
				pos = semi + 1;
			}
			// Оператор возврата: return E;
			else if (lex == LEX_RETURN) {
				int semi = FindSemicolon(pos + 1);
				IT::IDDATATYPE exprType = GetExprType(pos + 1, semi);
				EmitExpr(pos + 1, semi);
				std::ostringstream retSs;
				if (exprType == IT::SHORT) {
					retSs << "    movsx eax, ax\n";
				}
				retSs << "    jmp " << exitLabel << "\n";
				Out::WriteString(out_, retSs.str());
				pos = semi + 1;
			}
			// Цикл while (E) { ... };
			else if (lex == LEX_WHILE) {
				int openParen = pos + 1;
				int closeParen = FindCloseParen(openParen, lt_.size);
				std::string startLbl = NewLabel("WHILE_START");
				std::string endLbl = NewLabel("WHILE_END");
				Out::WriteString(out_, startLbl + ":\n");
				EmitExpr(openParen + 1, closeParen);
				std::ostringstream condSs;
				condSs << "    cmp ax, 0\n"
					<< "    je " << endLbl << "\n";
				Out::WriteString(out_, condSs.str());
				loopStack.push_back({ startLbl, endLbl, braceDepth + 1 });
				pos = closeParen + 1;
			}
			// Оператор break;
			else if (lex == LEX_BREAK) {
				if (!loopStack.empty()) {
					Out::WriteString(out_, "    jmp " + loopStack.back().endLabel + "\n");
				}
				pos = FindSemicolon(pos + 1) + 1;
			}
			// Присваивание (a = E;) или вызов функции как отдельный оператор (foo(W);)
			else if (lex == LEX_ID) {
				int semi = FindSemicolon(pos + 1);
				if (pos + 1 < lt_.size && lt_.table[pos + 1].lexema[0] == LEX_EQUALS) {
					int varIdxTI = lt_.table[pos].idxTI;
					EmitExpr(pos + 2, semi);
					std::ostringstream assignSs;
					if (it_.table[varIdxTI].iddatatype == IT::SHORT) {
						assignSs << "    movsx eax, ax\n";
					}
					assignSs << "    mov " << GetMasmVarName(varIdxTI) << ", eax\n";
					Out::WriteString(out_, assignSs.str());
				}
				else {
					EmitExpr(pos, semi);
				}
				pos = semi + 1;
			}
			else {
				pos++;
			}
		}
		if (pos < lt_.size && lt_.table[pos].lexema[0] == LEX_SEMICOLON) {
			pos++;
		}
		std::ostringstream endSs;
		endSs << exitLabel << ":\n";
		if (isMain) {
			endSs << "    push 0\n"
				<< "    call ExitProcess\n"
				<< "main ENDP\n\n";
		}
		else {
			endSs << "    ret\n"
				<< funcName << " ENDP\n\n";
		}
		Out::WriteString(out_, endSs.str());
	}
	// ========== РЕКУРСИВНЫЙ СПУСК ПО ПРИОРИТЕТАМ ВЫРАЖЕНИЙ ==========
	void Generator::EmitExpr(int from, int to) {
		while (from < to && lt_.table[from].lexema[0] == LEX_LEFTHESIS &&
			FindCloseParen(from, to) == to - 1) {
			from++;
			to--;
		}
		if (from >= to) return;
		EmitComparison(from, to);
	}
	// Приоритет 1 (самый низкий): ==, !=, <, >, <=, >=
	void Generator::EmitComparison(int from, int to) {
		int depth = 0;
		int opPos = -1;
		for (int i = from; i < to; ++i) {
			char c = lt_.table[i].lexema[0];
			if (c == LEX_LEFTHESIS) depth++;
			else if (c == LEX_RIGHTHESIS) depth--;
			else if (depth == 0 && c == LEX_COMP) {
				opPos = i;
			}
		}
		if (opPos != -1) {
			EmitComparison(from, opPos);
			Out::WriteString(out_, "    push eax\n");
			EmitAddSubOr(opPos + 1, to);
			Out::WriteString(out_, "    mov ebx, eax\n    pop eax\n");
			std::string opStr = lt_.table[opPos].op;
			std::string trueLbl = NewLabel("CMP_TRUE");
			std::string doneLbl = NewLabel("CMP_DONE");
			std::string jmpCmd = "je";
			if (opStr == "==") jmpCmd = "je";
			else if (opStr == "!=") jmpCmd = "jne";
			else if (opStr == "<")  jmpCmd = "jl";
			else if (opStr == ">")  jmpCmd = "jg";
			else if (opStr == "<=") jmpCmd = "jle";
			else if (opStr == ">=") jmpCmd = "jge";
			std::ostringstream ss;
			ss << "    cmp ax, bx\n"
				<< "    " << jmpCmd << " " << trueLbl << "\n"
				<< "    mov eax, 0\n"
				<< "    jmp " << doneLbl << "\n"
				<< trueLbl << ":\n"
				<< "    mov eax, 1\n"
				<< doneLbl << ":\n";
			Out::WriteString(out_, ss.str());
			return;
		}
		EmitAddSubOr(from, to);
	}
	// Приоритет 2: сложение (+), вычитание (-), побитовое ИЛИ (||)
	void Generator::EmitAddSubOr(int from, int to) {
		int depth = 0;
		int opPos = -1;
		for (int i = from; i < to; ++i) {
			char c = lt_.table[i].lexema[0];
			if (c == LEX_LEFTHESIS) depth++;
			else if (c == LEX_RIGHTHESIS) depth--;
			else if (depth == 0) {
				if (c == LEX_PLUS || c == LEX_BIT_OR) {
					opPos = i;
				}
				else if (c == LEX_MINUS && i > from) {
					char prev = lt_.table[i - 1].lexema[0];
					if (prev == LEX_ID || prev == LEX_LITERAL || prev == LEX_RIGHTHESIS) {
						opPos = i;
					}
				}
			}
		}
		if (opPos != -1) {
			EmitAddSubOr(from, opPos);
			Out::WriteString(out_, "    push eax\n");
			EmitMulDivAnd(opPos + 1, to);
			Out::WriteString(out_, "    mov ebx, eax\n    pop eax\n");
			char op = lt_.table[opPos].lexema[0];
			std::ostringstream ss;
			if (op == LEX_PLUS) {
				ss << "    add ax, bx\n    movsx eax, ax\n";
			}
			else if (op == LEX_MINUS) {
				ss << "    sub ax, bx\n    movsx eax, ax\n";
			}
			else if (op == LEX_BIT_OR) {
				ss << "    or ax, bx\n    movsx eax, ax\n";
			}
			Out::WriteString(out_, ss.str());
			return;
		}
		EmitMulDivAnd(from, to);
	}
	// Приоритет 3: умножение (*), деление (/), побитовое И (&&)
	void Generator::EmitMulDivAnd(int from, int to) {
		int depth = 0;
		int opPos = -1;
		for (int i = from; i < to; ++i) {
			char c = lt_.table[i].lexema[0];
			if (c == LEX_LEFTHESIS) depth++;
			else if (c == LEX_RIGHTHESIS) depth--;
			else if (depth == 0 && (c == LEX_STAR || c == LEX_DIRSLASH || c == LEX_BIT_AND)) {
				opPos = i;
			}
		}
		if (opPos != -1) {
			EmitMulDivAnd(from, opPos);
			Out::WriteString(out_, "    push eax\n");
			EmitUnary(opPos + 1, to);
			Out::WriteString(out_, "    mov ebx, eax\n    pop eax\n");
			char op = lt_.table[opPos].lexema[0];
			std::ostringstream ss;
			if (op == LEX_STAR) {
				ss << "    imul bx\n    movsx eax, ax\n";
			}
			else if (op == LEX_DIRSLASH) {
				ss << "    cmp bx, 0\n"
					<< "    je RUNTIME_DIV_ZERO\n"
					<< "    cwd\n"
					<< "    idiv bx\n"
					<< "    movsx eax, ax\n";
			}
			else if (op == LEX_BIT_AND) {
				ss << "    and ax, bx\n    movsx eax, ax\n";
			}
			Out::WriteString(out_, ss.str());
			return;
		}
		EmitUnary(from, to);
	}
	// Приоритет 4: унарный минус (-) и побитовое НЕ (~)
	void Generator::EmitUnary(int from, int to) {
		if (from >= to) return;
		char first = lt_.table[from].lexema[0];
		if (first == LEX_MINUS || first == LEX_BIT_NOT) {
			EmitUnary(from + 1, to);
			std::ostringstream ss;
			if (first == LEX_MINUS) {
				ss << "    neg ax\n    movsx eax, ax\n";
			}
			else {
				ss << "    not ax\n    movsx eax, ax\n";
			}
			Out::WriteString(out_, ss.str());
			return;
		}
		EmitPrimary(from, to);
	}
	// Приоритет 5 (высший): скобки, вызовы функций (stdcall справа налево), переменные и литералы
	void Generator::EmitPrimary(int from, int to) {
		if (from >= to) return;
		char first = lt_.table[from].lexema[0];
		if (first == LEX_LEFTHESIS) {
			EmitExpr(from + 1, to - 1);
			return;
		}
		if (first == LEX_ID && from + 1 < to && lt_.table[from + 1].lexema[0] == LEX_LEFTHESIS) {
			int funcIdxTI = lt_.table[from].idxTI;
			int closeParen = FindCloseParen(from + 1, to);
			std::vector<std::pair<int, int>> args;
			int argStart = from + 2;
			int depth = 0;
			for (int k = argStart; k <= closeParen; ++k) {
				char c = (k < closeParen) ? lt_.table[k].lexema[0] : LEX_COMMA;
				if (k < closeParen && c == LEX_LEFTHESIS) depth++;
				else if (k < closeParen && c == LEX_RIGHTHESIS) depth--;
				else if (depth == 0 && c == LEX_COMMA) {
					if (argStart < k) {
						args.push_back({ argStart, k });
					}
					argStart = k + 1;
				}
			}
			for (int a = (int)args.size() - 1; a >= 0; --a) {
				EmitExpr(args[a].first, args[a].second);
				Out::WriteString(out_, "    push eax\n");
			}
			Out::WriteString(out_, "    call " + GetMasmFuncName(funcIdxTI) + "\n");
			return;
		}
		int idxTI = lt_.table[from].idxTI;
		Out::WriteString(out_, "    mov eax, " + GetMasmVarName(idxTI) + "\n");
	}
	void Run(const LT::LexTable& lt, const IT::IdTable& it, Out::OUT& out) {
		Generator gen(lt, it, out);
		gen.Generate();
	}
} // namespace CodeGen