#include "stdafx.h"
#include "Sem.h"
#include "Error.h"
#include <vector>
#include <cstring>

namespace Semantic {

    namespace {

        int FindCloseParen(const LT::LexTable& lt, int openPos, int limit) {
            int depth = 0;
            for (int i = openPos; i < limit; ++i) {
                if (lt.table[i].lexema[0] == LEX_LEFTHESIS) depth++;
                else if (lt.table[i].lexema[0] == LEX_RIGHTHESIS) {
                    if (--depth == 0) return i;
                }
            }
            return limit;
        }

        int FindSemicolon(const LT::LexTable& lt, int pos) {
            while (pos < lt.size && lt.table[pos].lexema[0] != LEX_SEMICOLON) pos++;
            return pos;
        }

        // Проверка валидности индекса в IT (если LT_TI_NULLIDX / -1 -> ошибка 722)
        const IT::Entry& SafeGetId(const LT::LexTable& lt, const IT::IdTable& it, int ltPos) {
            int idx = lt.table[ltPos].idxTI;
            if (idx == LT_TI_NULLIDX || idx < 0 || idx >= it.size) {
                throw ERROR_THROW_LINE(722, lt.table[ltPos].sn);
            }
            return it.table[idx];
        }

        // Проверка повторного объявления переменных, параметров и функций в одной области видимости (723)
        void CheckDuplicateDeclarations(const LT::LexTable& lt, const IT::IdTable& it) {
            for (int i = 0; i < it.size; ++i) {
                if (it.table[i].idtype == IT::L) continue;

                for (int j = i + 1; j < it.size; ++j) {
                    if (it.table[j].idtype == IT::L) continue;

                    if (it.table[i].scope == it.table[j].scope &&
                        strcmp(it.table[i].id, it.table[j].id) == 0) {
                        int errLine = (it.table[j].idxfirstLE >= 0 && it.table[j].idxfirstLE < lt.size)
                            ? lt.table[it.table[j].idxfirstLE].sn
                            : 1;
                        throw ERROR_THROW_LINE(723, errLine);
                    }
                }
            }
        }

        bool IsZeroConst(const LT::LexTable& lt, const IT::IdTable& it, int from, int to) {
            while (from < to && (lt.table[from].lexema[0] == LEX_LEFTHESIS || lt.table[from].lexema[0] == LEX_MINUS)) from++;
            while (to > from && lt.table[to - 1].lexema[0] == LEX_RIGHTHESIS) to--;
            if (from + 1 != to || lt.table[from].lexema[0] != LEX_LITERAL) return false;

            const IT::Entry& lit = SafeGetId(lt, it, from);
            return lit.idtype == IT::L && lit.iddatatype == IT::SHORT && lit.value.vshort == 0;
        }

        IT::IDDATATYPE CheckExpr(const LT::LexTable& lt, const IT::IdTable& it, int from, int to) {
            auto readOperand = [&](int& pos) -> IT::IDDATATYPE {
                char lex = lt.table[pos].lexema[0];
                int line = lt.table[pos].sn;

                // Унарный минус (714) и побитовое НЕ (715)
                if (lex == LEX_MINUS || lex == LEX_BIT_NOT) {
                    pos++;
                    IT::IDDATATYPE t = CheckExpr(lt, it, pos, to);
                    pos = to;
                    if (t != IT::SHORT) {
                        throw ERROR_THROW_LINE(lex == LEX_BIT_NOT ? 715 : 714, line);
                    }
                    return IT::SHORT;
                }

                // Выражение в скобках
                if (lex == LEX_LEFTHESIS) {
                    int close = FindCloseParen(lt, pos, to);
                    IT::IDDATATYPE t = CheckExpr(lt, it, pos + 1, close);
                    pos = close + 1;
                    return t;
                }

                // Идентификатор или вызов функции
                if (lex == LEX_ID) {
                    // Безопасно достаем запись из IT (если idxTI == -1 -> кинет 722)
                    const IT::Entry& entry = SafeGetId(lt, it, pos);

                    // Вызов функции: id(...)
                    if (pos + 1 < to && lt.table[pos + 1].lexema[0] == LEX_LEFTHESIS) {
                        if (entry.idtype != IT::F)                     throw ERROR_THROW_LINE(710, line);
                        if (entry.func_meta.n_params > IT_MAX_PARAMS)  throw ERROR_THROW_LINE(703, line);

                        int close = FindCloseParen(lt, pos + 1, to);
                        std::vector<IT::IDDATATYPE> args;
                        int argStart = pos + 2;
                        int depth = 0;

                        for (int k = argStart; k <= close; ++k) {
                            char c = (k < close) ? lt.table[k].lexema[0] : LEX_COMMA;
                            if (k < close && c == LEX_LEFTHESIS) depth++;
                            else if (k < close && c == LEX_RIGHTHESIS) depth--;
                            else if (depth == 0 && c == LEX_COMMA) {
                                if (argStart < k) {
                                    args.push_back(CheckExpr(lt, it, argStart, k));
                                }
                                argStart = k + 1;
                            }
                        }

                        if ((int)args.size() > entry.func_meta.n_params) throw ERROR_THROW_LINE(711, line);
                        if ((int)args.size() < entry.func_meta.n_params) throw ERROR_THROW_LINE(712, line);

                        for (int a = 0; a < (int)args.size(); ++a) {
                            if (args[a] != entry.func_meta.params_types[a]) {
                                throw ERROR_THROW_LINE(713, line);
                            }
                        }

                        pos = close + 1;
                        return entry.iddatatype;
                    }

                    // Использование имени функции без вызова ()
                    if (entry.idtype == IT::F) throw ERROR_THROW_LINE(709, line);
                    pos++;
                    return entry.iddatatype;
                }

                // Литерал
                if (lex == LEX_LITERAL) {
                    const IT::Entry& lit = SafeGetId(lt, it, pos);
                    if (lit.iddatatype == IT::STR && lit.value.vstr.len == 0) {
                        throw ERROR_THROW_LINE(721, line);
                    }
                    pos++;
                    return lit.iddatatype;
                }

                throw ERROR_THROW_LINE(706, line);
                };

            int pos = from;
            IT::IDDATATYPE leftType = readOperand(pos);

            while (pos < to) {
                char op = lt.table[pos].lexema[0];
                int line = lt.table[pos].sn;
                int rhsStart = pos + 1;
                int rhsEnd = rhsStart;
                int depth = 0;

                if (rhsEnd < to && (lt.table[rhsEnd].lexema[0] == LEX_MINUS || lt.table[rhsEnd].lexema[0] == LEX_BIT_NOT)) {
                    rhsEnd++;
                }
                while (rhsEnd < to) {
                    char c = lt.table[rhsEnd].lexema[0];
                    if (c == LEX_LEFTHESIS) depth++;
                    else if (c == LEX_RIGHTHESIS) depth--;
                    else if (depth == 0 && (c == LEX_PLUS || c == LEX_MINUS || c == LEX_STAR ||
                        c == LEX_DIRSLASH || c == LEX_BIT_AND || c == LEX_BIT_OR || c == LEX_COMP)) {
                        break;
                    }
                    rhsEnd++;
                }

                IT::IDDATATYPE rightType = CheckExpr(lt, it, rhsStart, rhsEnd);

                // Операции сравнения (==, !=, <, >, <=, >=)
                if (op == LEX_COMP) {
                    if (leftType != rightType) throw ERROR_THROW_LINE(716, line);
                    if (leftType == IT::STR) throw ERROR_THROW_LINE(717, line);
                }
                // Побитовые операции (&&, ||)
                else if (op == LEX_BIT_AND || op == LEX_BIT_OR) {
                    if (leftType != IT::SHORT || rightType != IT::SHORT) throw ERROR_THROW_LINE(715, line);
                }
                // Арифметические операции (+, -, *, /)
                else {
                    if (leftType != IT::SHORT || rightType != IT::SHORT) throw ERROR_THROW_LINE(714, line);
                    if (op == LEX_DIRSLASH && IsZeroConst(lt, it, rhsStart, rhsEnd)) {
                        throw ERROR_THROW_LINE(718, line);
                    }
                }

                leftType = IT::SHORT;
                pos = rhsEnd;
            }

            return leftType;
        }

    } // namespace

    bool Run(const LT::LexTable& lt, const IT::IdTable& it) {
        if (lt.size <= 0) throw ERROR_THROW(701);

        // 1. Проверяем дубликаты переменных, параметров и функций в одной области видимости (723)
        CheckDuplicateDeclarations(lt, it);

        int mainCount = 0;
        bool hasReturn = false;
        IT::IDDATATYPE funcRetType = IT::UNDEF;
        int funcLine = 1;
        int braceDepth = 0;
        std::vector<int> whileLevels;

        for (int i = 0; i < lt.size; ) {
            char lex = lt.table[i].lexema[0];
            int line = lt.table[i].sn;

            // Директива import "путь";
            if (lex == LEX_IMPORT) {
                const IT::Entry& lit = SafeGetId(lt, it, i + 1);
                if (lit.iddatatype == IT::STR && lit.value.vstr.len == 0) {
                    throw ERROR_THROW_LINE(721, line);
                }
                i += 3;
            }
            else if (lex == LEX_MAIN) {
                if (++mainCount > 1) throw ERROR_THROW_LINE(702, line);
                hasReturn = false;
                funcRetType = IT::SHORT;
                funcLine = line;
                i++;
            }
            else if (lex == LEX_SHORT && i + 2 < lt.size && lt.table[i + 1].lexema[0] == LEX_FUNCTION) {
                const IT::Entry& fn = SafeGetId(lt, it, i + 2);
                if (fn.func_meta.n_params > IT_MAX_PARAMS) throw ERROR_THROW_LINE(703, line);
                hasReturn = false;
                funcRetType = fn.iddatatype;
                funcLine = line;
                i = FindCloseParen(lt, i + 3, lt.size) + 1;
            }
            // Обычное объявление переменной: short x;
            else if (lex == LEX_SHORT) {
                i = FindSemicolon(lt, i + 1) + 1;
            }
            else if (lex == LEX_LEFTBRACE) {
                braceDepth++;
                i++;
            }
            else if (lex == LEX_RIGHTBRACE) {
                if (!whileLevels.empty() && whileLevels.back() == braceDepth) {
                    whileLevels.pop_back();
                }
                if (--braceDepth == 0 && !hasReturn) {
                    throw ERROR_THROW_LINE(704, funcLine);
                }
                i++;
            }
            else if (lex == LEX_WHILE) {
                int close = FindCloseParen(lt, i + 1, lt.size);
                if (CheckExpr(lt, it, i + 2, close) != IT::SHORT) {
                    throw ERROR_THROW_LINE(719, line);
                }
                whileLevels.push_back(braceDepth + 1);
                i = close + 1;
            }
            else if (lex == LEX_BREAK) {
                if (whileLevels.empty()) throw ERROR_THROW_LINE(720, line);
                i += 2;
            }
            else if (lex == LEX_GET) {
                const IT::Entry& target = SafeGetId(lt, it, i + 1);
                if (target.idtype != IT::V && target.idtype != IT::P) throw ERROR_THROW_LINE(708, line);
                i += 3;
            }
            else if (lex == LEX_PRINT) {
                int semi = FindSemicolon(lt, i + 1);
                CheckExpr(lt, it, i + 1, semi);
                i = semi + 1;
            }
            else if (lex == LEX_RETURN) {
                int semi = FindSemicolon(lt, i + 1);
                if (CheckExpr(lt, it, i + 1, semi) != funcRetType) {
                    throw ERROR_THROW_LINE(705, line);
                }
                hasReturn = true;
                i = semi + 1;
            }
            else if (lex == LEX_ID) {
                int semi = FindSemicolon(lt, i + 1);
                if (i + 1 < lt.size && lt.table[i + 1].lexema[0] == LEX_EQUALS) {
                    const IT::Entry& lhs = SafeGetId(lt, it, i);
                    if (lhs.idtype != IT::V && lhs.idtype != IT::P) throw ERROR_THROW_LINE(707, line);
                    if (lhs.iddatatype != CheckExpr(lt, it, i + 2, semi)) {
                        throw ERROR_THROW_LINE(706, line);
                    }
                }
                else {
                    CheckExpr(lt, it, i, semi);
                }
                i = semi + 1;
            }
            else {
                i++;
            }
        }
        if (mainCount == 0) throw ERROR_THROW(701);
        return true;
    }
} // namespace Semantic