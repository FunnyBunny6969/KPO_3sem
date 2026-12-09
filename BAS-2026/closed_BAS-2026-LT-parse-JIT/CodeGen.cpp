#include "stdafx.h"
#include "CodeGen.h"
#include <sstream>
#include <utility>

namespace CodeGen {

	Generator::Generator(const LT::LexTable& lt, const IT::IdTable& it, Out::OUT& out)
		: lt_(lt), it_(it), out_(out), labelCounter_(0) {
	}

	std::string Generator::NewLabel(const std::string& prefix) {
		return prefix + "_" + std::to_string(++labelCounter_);
	}

	std::string Generator::GetMasmVarName(int idxTI) const {
		if (idxTI < 0 || idxTI >= it_.size) return "INVALID_VAR";
		return std::string("V_") + it_.table[idxTI].id + "_" + std::to_string(idxTI);
	}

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

	int Generator::FindSemicolon(int pos) const {
		while (pos < lt_.size && lt_.table[pos].lexema[0] != LEX_SEMICOLON) pos++;
		return pos;
	}

	IT::IDDATATYPE Generator::GetExprType(int from, int to) const {
		while (from < to && lt_.table[from].lexema[0] == LEX_LEFTHESIS &&
			FindCloseParen(from, to) == to - 1) {
			from++;
			to--;
		}
		if (from >= to) return IT::SHORT;

		// Если в выражении есть любая унарная или бинарная операция — результат всегда SHORT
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

		// Иначе это одиночный идентификатор, литерал или вызов функции
		char first = lt_.table[from].lexema[0];
		if (first == LEX_ID || first == LEX_LITERAL) {
			int idxTI = lt_.table[from].idxTI;
			if (idxTI >= 0 && idxTI < it_.size) {
				return it_.table[idxTI].iddatatype;
			}
		}
		return IT::SHORT;
	}

	void Generator::Generate() {
		EmitHeader();
		EmitDataSection();
		EmitCodeSection();
	}

	void Generator::EmitHeader() {
		std::ostringstream ss;
		ss << ".586\n"
			<< ".model flat, stdcall\n"
			<< "includelib libucrt.lib\n"
			<< "includelib kernel32.lib\n";

		// Автоматически подключаем все библиотеки из директив import "путь"; ('I' 'l' ';')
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

		ss << "\nExitProcess PROTO :DWORD\n"
			<< "SetConsoleCP PROTO :DWORD\n"
			<< "SetConsoleOutputCP PROTO :DWORD\n\n"
			<< "_std_print_short PROTO :SDWORD\n"
			<< "_std_print_char  PROTO :DWORD\n"
			<< "_std_print_str   PROTO :DWORD\n"
			<< "_std_input_short PROTO\n"
			<< "_std_input_char  PROTO\n";

		// Автоматически генерируем PROTO для всех импортированных функций из IT (idxfirstLE == -1)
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


	void Generator::EmitDataSection() {
		std::ostringstream ss;

		ss << ".const\n";
		ss << "    EMPTY_STR BYTE 0\n";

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
				ss << "    " << masmName << "_RAW BYTE ";
				if (entry.value.vstr.len == 0) {
					ss << "0\n";
				}
				else {
					for (int j = 0; j < entry.value.vstr.len; ++j) {
						if (j > 0) ss << ", ";
						ss << static_cast<int>(static_cast<unsigned char>(entry.value.vstr.str[j]));
					}
					ss << ", 0\n";
				}
				ss << "    " << masmName << " DWORD OFFSET " << masmName << "_RAW\n";
			}
		}

		ss << "\n.data\n";
		for (int i = 0; i < it_.size; ++i) {
			const IT::Entry& entry = it_.table[i];
			if (entry.idtype != IT::V && entry.idtype != IT::P) continue;
			// Переменные и параметры пользовательских функций (scope >= 0) теперь живут в стеке (LOCAL)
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

	void Generator::EmitCodeSection() {
		Out::WriteString(out_, ".code\n\n");

		// Сначала генерируем пользовательские функции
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

		// Затем генерируем точку входа main
		i = 0;
		while (i < lt_.size) {
			if (lt_.table[i].lexema[0] == LEX_MAIN) {
				EmitFunction(i, true);
				break;
			}
			i++;
		}

		Out::WriteString(out_, "RUNTIME_DIV_ZERO:\n    push -1\n    call ExitProcess\n\nend main\n");
	}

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
			pos++; // пропускаем 'm'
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

			// Выделяем на стеке все локальные переменные и копии параметров этой функции (для рекурсии!)
			for (int k = 0; k < it_.size; ++k) {
				const IT::Entry& localEntry = it_.table[k];
				if (localEntry.scope == funcIdxTI && (localEntry.idtype == IT::V || localEntry.idtype == IT::P)) {
					std::string masmType = (localEntry.iddatatype == IT::SHORT) ? "SDWORD" : "DWORD";
					ss << "    LOCAL " << GetMasmVarName(k) << ":" << masmType << "\n";
				}
			}
			ss << "\n";

			for (size_t p = 0; p < paramIdxTI.size(); ++p) {
				ss << "    mov eax, P_ARG_" << p << "\n"
					<< "    mov " << GetMasmVarName(paramIdxTI[p]) << ", eax\n";
			}
			ss << "\n";


			pos = closeParen + 1;
		}

		Out::WriteString(out_, ss.str());

		// Пропускаем открывающую '{' тела функции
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
			// Объявление переменной: short a;
			else if (lex == LEX_SHORT) {
				pos = FindSemicolon(pos + 1) + 1;
			}
			// Ввод: get a;
			else if (lex == LEX_GET) {
				int varIdxTI = lt_.table[pos + 1].idxTI;


				IT::IDDATATYPE dt = it_.table[varIdxTI].iddatatype;
				std::ostringstream inpSs;
				if (dt == IT::SHORT) {
					inpSs << "    call _std_input_short\n"
						<< "    movsx eax, ax\n"
						<< "    mov " << GetMasmVarName(varIdxTI) << ", eax\n";
				}
				else if (dt == IT::CHAR) {
					inpSs << "    call _std_input_char\n"
						<< "    mov " << GetMasmVarName(varIdxTI) << ", eax\n";
				}
				Out::WriteString(out_, inpSs.str());
				pos = FindSemicolon(pos + 1) + 1;
			}
			// Вывод: print E;
			else if (lex == LEX_PRINT) {
				int semi = FindSemicolon(pos + 1);
				IT::IDDATATYPE exprType = GetExprType(pos + 1, semi);
				EmitExpr(pos + 1, semi);
				std::ostringstream prnSs;
				prnSs << "    push eax\n";
				if (exprType == IT::SHORT) prnSs << "    call _std_print_short\n";
				else if (exprType == IT::CHAR) prnSs << "    call _std_print_char\n";
				else if (exprType == IT::STR) prnSs << "    call _std_print_str\n";
				Out::WriteString(out_, prnSs.str());
				pos = semi + 1;
			}
			// Возврат: return E;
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
			// Цикл: while (E) { ... };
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
			// Присваивание (a = E;) или вызов функции (foo(W);)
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
		// Пропускаем ';' после закрывающей '}' функции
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
	// ========== ГЕНЕРАЦИЯ ВЫРАЖЕНИЙ С УЧЁТОМ ПРИОРИТЕТОВ ==========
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
	// Приоритет 2: +, -, ||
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
	// Приоритет 3: *, /, &&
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
	// Приоритет 4: унарные '-' и '~'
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
	// Приоритет 5 (высший): скобки, вызовы функций, переменные и литералы
	void Generator::EmitPrimary(int from, int to) {
		if (from >= to) return;
		char first = lt_.table[from].lexema[0];
		if (first == LEX_LEFTHESIS) {
			EmitExpr(from + 1, to - 1);
			return;
		}
		// Вызов функции: id(arg1, arg2, ...)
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
			// По соглашению stdcall аргументы кладутся в стек справа налево
			for (int a = (int)args.size() - 1; a >= 0; --a) {
				EmitExpr(args[a].first, args[a].second);
				Out::WriteString(out_, "    push eax\n");
			}
			Out::WriteString(out_, "    call " + GetMasmFuncName(funcIdxTI) + "\n");
			return;
		}
		// Переменная, параметр или литерал
		int idxTI = lt_.table[from].idxTI;
		Out::WriteString(out_, "    mov eax, " + GetMasmVarName(idxTI) + "\n");
	}
	void Run(const LT::LexTable& lt, const IT::IdTable& it, Out::OUT& out) {
		Generator gen(lt, it, out);
		gen.Generate();
	}
} // namespace CodeGen