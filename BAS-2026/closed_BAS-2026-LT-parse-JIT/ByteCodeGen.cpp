#include "stdafx.h"
#include "ByteCodeGen.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>
#include <string>
#include <unordered_map>

namespace ByteCodeGen {

    namespace {
        struct LoopPatch {
            int startIp;
            std::vector<int> breakJmpIndices;
            int braceDepth;
        };

        struct GenState {
            const LT::LexTable* lt;
            const IT::IdTable* it;
            ByteCode::ProgramModule mod;

            std::unordered_map<int, int32_t> constMap;
            std::unordered_map<int, int32_t> globalMap;
            std::unordered_map<int, int32_t> localMap;
            std::unordered_map<int, int32_t> funcMap;
            std::unordered_map<int, int32_t> extMap;

            std::vector<int32_t> retPatchList;
        };

        ByteCode::ValueType ToValueType(IT::IDDATATYPE dt) {
            switch (dt) {
            case IT::SHORT: return ByteCode::ValueType::SHORT;
            case IT::CHAR:  return ByteCode::ValueType::CHAR;
            case IT::STR:   return ByteCode::ValueType::STR;
            default:        return ByteCode::ValueType::SHORT;
            }
        }

        int32_t Emit(GenState& st, ByteCode::OpCode op, int32_t operand = 0, uint8_t flags = 0) {
            ByteCode::Instruction instr{};
            instr.op = op;
            instr.flags = flags;
            instr.reserved = 0;
            instr.operand = operand;
            st.mod.code.push_back(instr);
            return static_cast<int32_t>(st.mod.code.size() - 1);
        }

        void PatchOperand(GenState& st, int32_t instrIdx, int32_t newOperand) {
            if (instrIdx >= 0 && instrIdx < static_cast<int32_t>(st.mod.code.size())) {
                st.mod.code[instrIdx].operand = newOperand;
            }
        }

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

        IT::IDDATATYPE GetExprType(const LT::LexTable& lt, const IT::IdTable& it, int from, int to) {
            while (from < to && lt.table[from].lexema[0] == LEX_LEFTHESIS &&
                FindCloseParen(lt, from, to) == to - 1) {
                from++;
                to--;
            }
            if (from >= to) return IT::SHORT;

            int depth = 0;
            for (int i = from; i < to; ++i) {
                char c = lt.table[i].lexema[0];
                if (c == LEX_LEFTHESIS) depth++;
                else if (c == LEX_RIGHTHESIS) depth--;
                else if (depth == 0 && (c == LEX_PLUS || c == LEX_MINUS || c == LEX_STAR ||
                    c == LEX_DIRSLASH || c == LEX_BIT_AND || c == LEX_BIT_OR ||
                    c == LEX_BIT_NOT || c == LEX_COMP)) {
                    return IT::SHORT;
                }
            }

            char first = lt.table[from].lexema[0];
            if (first == LEX_ID || first == LEX_LITERAL) {
                int idxTI = lt.table[from].idxTI;
                if (idxTI >= 0 && idxTI < it.size) {
                    return it.table[idxTI].iddatatype;
                }
            }
            return IT::SHORT;
        }

        void BuildTables(GenState& st) {
            const LT::LexTable& lt = *st.lt;
            const IT::IdTable& it = *st.it;

            std::string defaultLib = "StdLib";
            for (int i = 0; i + 2 < lt.size; ++i) {
                if (lt.table[i].lexema[0] == LEX_IMPORT &&
                    lt.table[i + 1].lexema[0] == LEX_LITERAL) {
                    int litIdx = lt.table[i + 1].idxTI;
                    if (litIdx >= 0 && litIdx < it.size && it.table[litIdx].iddatatype == IT::STR) {
                        defaultLib.assign(it.table[litIdx].value.vstr.str,
                            static_cast<unsigned char>(it.table[litIdx].value.vstr.len));
                        break;
                    }
                }
            }

            for (int i = 0; i < it.size; ++i) {
                const IT::Entry& e = it.table[i];

                if (e.idtype == IT::L) {
                    ByteCode::ConstantEntry ce{};
                    ce.type = ToValueType(e.iddatatype);
                    if (e.iddatatype == IT::SHORT) {
                        ce.intVal = e.value.vshort;
                    }
                    else if (e.iddatatype == IT::CHAR) {
                        ce.intVal = static_cast<unsigned char>(e.value.vchar);
                    }
                    else if (e.iddatatype == IT::STR) {
                        ce.strVal.assign(e.value.vstr.str, static_cast<unsigned char>(e.value.vstr.len));
                    }
                    st.constMap[i] = static_cast<int32_t>(st.mod.constants.size());
                    st.mod.constants.push_back(std::move(ce));
                }
                else if ((e.idtype == IT::V || e.idtype == IT::P) && e.scope < 0) {
                    st.globalMap[i] = static_cast<int32_t>(st.mod.globals.size());
                    st.mod.globals.push_back(ToValueType(e.iddatatype));
                }
                else if (e.idtype == IT::F) {
                    if (e.idxfirstLE == -1) {
                        auto typeChar = [](IT::IDDATATYPE dt) -> char {
                            if (dt == IT::SHORT) return 's';
                            if (dt == IT::CHAR)  return 'c';
                            if (dt == IT::STR)   return 't';
                            return 's';
                        };

                        ByteCode::ExtFuncDescriptor ext{};
                        ext.libPath = defaultLib;
                        ext.basName = e.id;
                        ext.retType = ToValueType(e.iddatatype);

                        std::string mangled = "_bas_";
                        mangled += typeChar(e.iddatatype);
                        mangled += '_';
                        mangled += e.id;

                        for (int p = 0; p < e.func_meta.n_params; ++p) {
                            ext.paramTypes.push_back(ToValueType(e.func_meta.params_types[p]));
                            mangled += '_';
                            mangled += typeChar(e.func_meta.params_types[p]);
                        }
                        ext.mangledName = mangled;

                        st.extMap[i] = static_cast<int32_t>(st.mod.externals.size());
                        st.mod.externals.push_back(std::move(ext));
                    }
                    else {
                        ByteCode::FuncDescriptor fd{};
                        fd.name = e.id;
                        fd.entryIp = 0;
                        fd.paramCount = static_cast<uint16_t>(e.func_meta.n_params);
                        fd.localCount = static_cast<uint16_t>(e.func_meta.n_params);

                        st.funcMap[i] = static_cast<int32_t>(st.mod.functions.size());
                        st.mod.functions.push_back(std::move(fd));
                    }
                }
            }

            ByteCode::FuncDescriptor mainFd{};
            mainFd.name = "main";
            mainFd.entryIp = 0;
            mainFd.paramCount = 0;
            mainFd.localCount = 0;
            st.mod.entryFuncIdx = static_cast<uint16_t>(st.mod.functions.size());
            st.funcMap[MAIN_SCOPE] = st.mod.entryFuncIdx;
            st.mod.functions.push_back(std::move(mainFd));
        }

        void CompileExpr(GenState& st, int from, int to);
        void CompileComparison(GenState& st, int from, int to);
        void CompileAddSubOr(GenState& st, int from, int to);
        void CompileMulDivAnd(GenState& st, int from, int to);
        void CompileUnary(GenState& st, int from, int to);
        void CompilePrimary(GenState& st, int from, int to);

        void CompileExpr(GenState& st, int from, int to) {
            const LT::LexTable& lt = *st.lt;
            while (from < to && lt.table[from].lexema[0] == LEX_LEFTHESIS &&
                FindCloseParen(lt, from, to) == to - 1) {
                from++;
                to--;
            }
            if (from >= to) return;
            CompileComparison(st, from, to);
        }

        void CompileComparison(GenState& st, int from, int to) {
            const LT::LexTable& lt = *st.lt;
            int depth = 0;
            int opPos = -1;
            for (int i = from; i < to; ++i) {
                char c = lt.table[i].lexema[0];
                if (c == LEX_LEFTHESIS) depth++;
                else if (c == LEX_RIGHTHESIS) depth--;
                else if (depth == 0 && c == LEX_COMP) {
                    opPos = i;
                }
            }
            if (opPos != -1) {
                CompileComparison(st, from, opPos);
                CompileAddSubOr(st, opPos + 1, to);
                std::string opStr = lt.table[opPos].op;
                if (opStr == "==")      Emit(st, ByteCode::OpCode::CMP_EQ);
                else if (opStr == "!=") Emit(st, ByteCode::OpCode::CMP_NE);
                else if (opStr == "<")  Emit(st, ByteCode::OpCode::CMP_LT);
                else if (opStr == ">")  Emit(st, ByteCode::OpCode::CMP_GT);
                else if (opStr == "<=") Emit(st, ByteCode::OpCode::CMP_LE);
                else if (opStr == ">=") Emit(st, ByteCode::OpCode::CMP_GE);
                return;
            }
            CompileAddSubOr(st, from, to);
        }

        void CompileAddSubOr(GenState& st, int from, int to) {
            const LT::LexTable& lt = *st.lt;
            int depth = 0;
            int opPos = -1;
            for (int i = from; i < to; ++i) {
                char c = lt.table[i].lexema[0];
                if (c == LEX_LEFTHESIS) depth++;
                else if (c == LEX_RIGHTHESIS) depth--;
                else if (depth == 0) {
                    if (c == LEX_PLUS || c == LEX_BIT_OR) {
                        opPos = i;
                    }
                    else if (c == LEX_MINUS && i > from) {
                        char prev = lt.table[i - 1].lexema[0];
                        if (prev == LEX_ID || prev == LEX_LITERAL || prev == LEX_RIGHTHESIS) {
                            opPos = i;
                        }
                    }
                }
            }
            if (opPos != -1) {
                CompileAddSubOr(st, from, opPos);
                CompileMulDivAnd(st, opPos + 1, to);
                char op = lt.table[opPos].lexema[0];
                if (op == LEX_PLUS)        Emit(st, ByteCode::OpCode::ADD);
                else if (op == LEX_MINUS)  Emit(st, ByteCode::OpCode::SUB);
                else if (op == LEX_BIT_OR) Emit(st, ByteCode::OpCode::BIT_OR);
                return;
            }
            CompileMulDivAnd(st, from, to);
        }

        void CompileMulDivAnd(GenState& st, int from, int to) {
            const LT::LexTable& lt = *st.lt;
            int depth = 0;
            int opPos = -1;
            for (int i = from; i < to; ++i) {
                char c = lt.table[i].lexema[0];
                if (c == LEX_LEFTHESIS) depth++;
                else if (c == LEX_RIGHTHESIS) depth--;
                else if (depth == 0 && (c == LEX_STAR || c == LEX_DIRSLASH || c == LEX_BIT_AND)) {
                    opPos = i;
                }
            }
            if (opPos != -1) {
                CompileMulDivAnd(st, from, opPos);
                CompileUnary(st, opPos + 1, to);
                char op = lt.table[opPos].lexema[0];
                if (op == LEX_STAR)          Emit(st, ByteCode::OpCode::MUL);
                else if (op == LEX_DIRSLASH) Emit(st, ByteCode::OpCode::DIV);
                else if (op == LEX_BIT_AND)  Emit(st, ByteCode::OpCode::BIT_AND);
                return;
            }
            CompileUnary(st, from, to);
        }

        void CompileUnary(GenState& st, int from, int to) {
            if (from >= to) return;
            const LT::LexTable& lt = *st.lt;
            char first = lt.table[from].lexema[0];
            if (first == LEX_MINUS || first == LEX_BIT_NOT) {
                CompileUnary(st, from + 1, to);
                Emit(st, first == LEX_MINUS ? ByteCode::OpCode::NEG : ByteCode::OpCode::BIT_NOT);
                return;
            }
            CompilePrimary(st, from, to);
        }

        void CompilePrimary(GenState& st, int from, int to) {
            if (from >= to) return;
            const LT::LexTable& lt = *st.lt;
            const IT::IdTable& it = *st.it;
            char first = lt.table[from].lexema[0];

            if (first == LEX_LEFTHESIS) {
                CompileExpr(st, from + 1, to - 1);
                return;
            }

            if (first == LEX_ID && from + 1 < to && lt.table[from + 1].lexema[0] == LEX_LEFTHESIS) {
                int funcIdxTI = lt.table[from].idxTI;
                int closeParen = FindCloseParen(lt, from + 1, to);
                std::vector<std::pair<int, int>> args;
                int argStart = from + 2;
                int depth = 0;

                for (int k = argStart; k <= closeParen; ++k) {
                    char c = (k < closeParen) ? lt.table[k].lexema[0] : LEX_COMMA;
                    if (k < closeParen && c == LEX_LEFTHESIS) depth++;
                    else if (k < closeParen && c == LEX_RIGHTHESIS) depth--;
                    else if (depth == 0 && c == LEX_COMMA) {
                        if (argStart < k) {
                            args.push_back({ argStart, k });
                        }
                        argStart = k + 1;
                    }
                }

                for (size_t a = 0; a < args.size(); ++a) {
                    CompileExpr(st, args[a].first, args[a].second);
                }

                if (it.table[funcIdxTI].idxfirstLE == -1) {
                    Emit(st, ByteCode::OpCode::CALL_EXT, st.extMap[funcIdxTI]);
                }
                else {
                    Emit(st, ByteCode::OpCode::CALL, st.funcMap[funcIdxTI]);
                }
                return;
            }

            int idxTI = lt.table[from].idxTI;
            if (it.table[idxTI].idtype == IT::L) {
                Emit(st, ByteCode::OpCode::PUSH_CONST, st.constMap[idxTI]);
            }
            else if (st.localMap.count(idxTI)) {
                Emit(st, ByteCode::OpCode::PUSH_LOCAL, st.localMap[idxTI]);
            }
            else {
                Emit(st, ByteCode::OpCode::PUSH_GLOB, st.globalMap[idxTI]);
            }
        }

        void CompileFunction(GenState& st, int& pos, bool isMain) {
            const LT::LexTable& lt = *st.lt;
            const IT::IdTable& it = *st.it;

            st.localMap.clear();
            st.retPatchList.clear();

            int funcIdxTI = isMain ? MAIN_SCOPE : lt.table[pos + 2].idxTI;
            int32_t fDescIdx = st.funcMap[funcIdxTI];
            st.mod.functions[fDescIdx].entryIp = static_cast<uint32_t>(st.mod.code.size());

            if (isMain) {
                pos++;
            }
            else {
                int openParen = pos + 3;
                int closeParen = FindCloseParen(lt, openParen, lt.size);

                int32_t slot = 0;
                for (int k = openParen + 1; k < closeParen; ++k) {
                    if (lt.table[k].lexema[0] == LEX_ID) {
                        st.localMap[lt.table[k].idxTI] = slot++;
                    }
                }
                for (int k = 0; k < it.size; ++k) {
                    if (it.table[k].scope == funcIdxTI && it.table[k].idtype == IT::V) {
                        st.localMap[k] = slot++;
                    }
                }
                st.mod.functions[fDescIdx].localCount = static_cast<uint16_t>(slot);
                pos = closeParen + 1;
            }

            if (pos < lt.size && lt.table[pos].lexema[0] == LEX_LEFTBRACE) {
                pos++;
            }

            int braceDepth = 1;
            std::vector<LoopPatch> loopStack;

            while (pos < lt.size && braceDepth > 0) {
                char lex = lt.table[pos].lexema[0];

                if (lex == LEX_LEFTBRACE) {
                    braceDepth++;
                    pos++;
                }
                else if (lex == LEX_RIGHTBRACE) {
                    if (!loopStack.empty() && loopStack.back().braceDepth == braceDepth) {
                        Emit(st, ByteCode::OpCode::JMP, loopStack.back().startIp);
                        int32_t endIp = static_cast<int32_t>(st.mod.code.size());
                        for (int brkIdx : loopStack.back().breakJmpIndices) {
                            PatchOperand(st, brkIdx, endIp);
                        }
                        loopStack.pop_back();
                    }
                    braceDepth--;
                    pos++;
                }
                else if (lex == LEX_SEMICOLON) {
                    pos++;
                }
                else if (lex == LEX_SHORT) {
                    pos = FindSemicolon(lt, pos + 1) + 1;
                }
                else if (lex == LEX_GET) {
                    int varIdxTI = lt.table[pos + 1].idxTI;
                    auto vt = ToValueType(it.table[varIdxTI].iddatatype);
                    Emit(st, ByteCode::OpCode::INPUT, static_cast<int32_t>(vt));

                    if (st.localMap.count(varIdxTI)) {
                        Emit(st, ByteCode::OpCode::POP_LOCAL, st.localMap[varIdxTI]);
                    }
                    else {
                        Emit(st, ByteCode::OpCode::POP_GLOB, st.globalMap[varIdxTI]);
                    }
                    pos = FindSemicolon(lt, pos + 1) + 1;
                }
                else if (lex == LEX_PRINT) {
                    int semi = FindSemicolon(lt, pos + 1);
                    IT::IDDATATYPE exprType = GetExprType(lt, it, pos + 1, semi);
                    CompileExpr(st, pos + 1, semi);
                    Emit(st, ByteCode::OpCode::PRINT, static_cast<int32_t>(ToValueType(exprType)));
                    pos = semi + 1;
                }
                else if (lex == LEX_RETURN) {
                    int semi = FindSemicolon(lt, pos + 1);
                    CompileExpr(st, pos + 1, semi);
                    st.retPatchList.push_back(Emit(st, ByteCode::OpCode::JMP, 0));
                    pos = semi + 1;
                }
                else if (lex == LEX_WHILE) {
                    int openParen = pos + 1;
                    int closeParen = FindCloseParen(lt, openParen, lt.size);
                    int32_t startIp = static_cast<int32_t>(st.mod.code.size());

                    CompileExpr(st, openParen + 1, closeParen);
                    int32_t jzIdx = Emit(st, ByteCode::OpCode::JZ, 0);

                    LoopPatch lp{};
                    lp.startIp = startIp;
                    lp.breakJmpIndices.push_back(jzIdx);
                    lp.braceDepth = braceDepth + 1;
                    loopStack.push_back(std::move(lp));

                    pos = closeParen + 1;
                }
                else if (lex == LEX_BREAK) {
                    if (!loopStack.empty()) {
                        int32_t jmpIdx = Emit(st, ByteCode::OpCode::JMP, 0);
                        loopStack.back().breakJmpIndices.push_back(jmpIdx);
                    }
                    pos = FindSemicolon(lt, pos + 1) + 1;
                }
                else if (lex == LEX_ID) {
                    int semi = FindSemicolon(lt, pos + 1);
                    if (pos + 1 < lt.size && lt.table[pos + 1].lexema[0] == LEX_EQUALS) {
                        int varIdxTI = lt.table[pos].idxTI;
                        CompileExpr(st, pos + 2, semi);
                        if (st.localMap.count(varIdxTI)) {
                            Emit(st, ByteCode::OpCode::POP_LOCAL, st.localMap[varIdxTI]);
                        }
                        else {
                            Emit(st, ByteCode::OpCode::POP_GLOB, st.globalMap[varIdxTI]);
                        }
                    }
                    else {
                        CompileExpr(st, pos, semi);
                    }
                    pos = semi + 1;
                }
                else {
                    pos++;
                }
            }

            if (pos < lt.size && lt.table[pos].lexema[0] == LEX_SEMICOLON) {
                pos++;
            }

            int32_t exitIp = static_cast<int32_t>(st.mod.code.size());
            for (int32_t rIdx : st.retPatchList) {
                PatchOperand(st, rIdx, exitIp);
            }

            if (isMain) {
                Emit(st, ByteCode::OpCode::HALT, 0);
            }
            else {
                Emit(st, ByteCode::OpCode::RET, 0);
            }
        }

        template <typename T>
        void WritePod(std::ofstream& f, const T& val) {
            f.write(reinterpret_cast<const char*>(&val), sizeof(T));
        }

        void WriteString(std::ofstream& f, const std::string& s) {
            uint16_t len = static_cast<uint16_t>(s.size());
            WritePod(f, len);
            if (len > 0) {
                f.write(s.data(), len);
            }
        }
    }

    void Serialize(const ByteCode::ProgramModule& mod, const std::filesystem::path& outPath) {
        std::ofstream f(outPath, std::ios::binary | std::ios::trunc);
        if (!f.is_open()) {
            throw std::runtime_error("Не удалось создать бинарный файл байт-кода: " + outPath.string());
        }

        ByteCode::FileHeader hdr{};
        hdr.magic = ByteCode::BVM_MAGIC;
        hdr.version = ByteCode::BVM_VERSION;
        hdr.entryFuncIdx = mod.entryFuncIdx;
        hdr.constCount = static_cast<uint32_t>(mod.constants.size());
        hdr.globalCount = static_cast<uint32_t>(mod.globals.size());
        hdr.funcCount = static_cast<uint32_t>(mod.functions.size());
        hdr.extCount = static_cast<uint32_t>(mod.externals.size());
        hdr.codeCount = static_cast<uint32_t>(mod.code.size());
        WritePod(f, hdr);

        for (const auto& c : mod.constants) {
            WritePod(f, c.type);
            if (c.type == ByteCode::ValueType::STR) {
                WriteString(f, c.strVal);
            }
            else {
                WritePod(f, c.intVal);
            }
        }

        for (const auto& g : mod.globals) {
            WritePod(f, g);
        }

        for (const auto& fn : mod.functions) {
            WriteString(f, fn.name);
            WritePod(f, fn.entryIp);
            WritePod(f, fn.paramCount);
            WritePod(f, fn.localCount);
        }

        for (const auto& ext : mod.externals) {
            WriteString(f, ext.libPath);
            WriteString(f, ext.basName);
            WriteString(f, ext.mangledName);
            WritePod(f, ext.retType);
            uint8_t pCount = static_cast<uint8_t>(ext.paramTypes.size());
            WritePod(f, pCount);
            for (auto pt : ext.paramTypes) {
                WritePod(f, pt);
            }
        }

        if (!mod.code.empty()) {
            f.write(reinterpret_cast<const char*>(mod.code.data()),
                mod.code.size() * sizeof(ByteCode::Instruction));
        }

        f.close();
    }

    void DumpHexListing(const std::filesystem::path& bvmPath, Log::LOG& log) {
        if (!log.stream || !log.stream->is_open()) return;

        std::ifstream f(bvmPath, std::ios::binary);
        if (!f.is_open()) return;

        std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(f)),
                                    std::istreambuf_iterator<char>());
        f.close();

        *log.stream << "\n=== HEX-ЛИСТИНГ БИНАРНОГО ФАЙЛА (.bvm) ===\n";
        *log.stream << "Файл: " << bvmPath.filename().string()
                    << " | Размер: " << bytes.size() << " байт\n";
        *log.stream << "Смещение  | 00 01 02 03 04 05 06 07  08 09 0A 0B 0C 0D 0E 0F | ASCII\n";
        *log.stream << "----------+-------------------------------------------------+-----------------\n";

        for (size_t offset = 0; offset < bytes.size(); offset += 16) {
            std::ostringstream line;
            line << std::uppercase << std::hex << std::setw(8) << std::setfill('0') << offset << "  | ";

            for (size_t i = 0; i < 16; ++i) {
                if (i == 8) line << " ";
                if (offset + i < bytes.size()) {
                    line << std::setw(2) << std::setfill('0')
                         << static_cast<int>(bytes[offset + i]) << " ";
                }
                else {
                    line << "   ";
                }
            }

            line << "| ";
            for (size_t i = 0; i < 16 && offset + i < bytes.size(); ++i) {
                uint8_t b = bytes[offset + i];
                if (b >= 32 && b != 127) {
                    line << static_cast<char>(b);
                }
                else {
                    line << '.';
                }
            }

            *log.stream << line.str() << "\n";
        }
        *log.stream << "==========================================================\n";
    }

    void DumpDisasm(const ByteCode::ProgramModule& mod, Log::LOG& log) {
        if (!log.stream || !log.stream->is_open()) return;

        auto opName = [](ByteCode::OpCode op) -> const char* {
            switch (op) {
            case ByteCode::OpCode::NOP:        return "NOP";
            case ByteCode::OpCode::PUSH_CONST: return "PUSH_CONST";
            case ByteCode::OpCode::PUSH_LOCAL: return "PUSH_LOCAL";
            case ByteCode::OpCode::POP_LOCAL:  return "POP_LOCAL";
            case ByteCode::OpCode::PUSH_GLOB:  return "PUSH_GLOB";
            case ByteCode::OpCode::POP_GLOB:   return "POP_GLOB";
            case ByteCode::OpCode::ADD:        return "ADD";
            case ByteCode::OpCode::SUB:        return "SUB";
            case ByteCode::OpCode::MUL:        return "MUL";
            case ByteCode::OpCode::DIV:        return "DIV";
            case ByteCode::OpCode::NEG:        return "NEG";
            case ByteCode::OpCode::BIT_AND:    return "BIT_AND";
            case ByteCode::OpCode::BIT_OR:     return "BIT_OR";
            case ByteCode::OpCode::BIT_NOT:    return "BIT_NOT";
            case ByteCode::OpCode::CMP_EQ:     return "CMP_EQ";
            case ByteCode::OpCode::CMP_NE:     return "CMP_NE";
            case ByteCode::OpCode::CMP_LT:     return "CMP_LT";
            case ByteCode::OpCode::CMP_GT:     return "CMP_GT";
            case ByteCode::OpCode::CMP_LE:     return "CMP_LE";
            case ByteCode::OpCode::CMP_GE:     return "CMP_GE";
            case ByteCode::OpCode::JMP:        return "JMP";
            case ByteCode::OpCode::JZ:         return "JZ";
            case ByteCode::OpCode::CALL:       return "CALL";
            case ByteCode::OpCode::CALL_EXT:   return "CALL_EXT";
            case ByteCode::OpCode::RET:        return "RET";
            case ByteCode::OpCode::PRINT:      return "PRINT";
            case ByteCode::OpCode::INPUT:      return "INPUT";
            case ByteCode::OpCode::HALT:       return "HALT";
            default:                           return "UNKNOWN";
            }
        };

        auto typeName = [](ByteCode::ValueType vt) -> const char* {
            switch (vt) {
            case ByteCode::ValueType::SHORT: return "SHORT";
            case ByteCode::ValueType::CHAR:  return "CHAR";
            case ByteCode::ValueType::STR:   return "STR";
            default:                         return "UNDEF";
            }
        };

        *log.stream << "\n=== РАСШИФРОВКА СЕКЦИЙ БАЙТ-КОДА (.bvm) ===\n";
        *log.stream << "[1. ЗАГОЛОВОК] magic=BVM1 | ver=" << ByteCode::BVM_VERSION
                    << " | entryFunc=" << mod.entryFuncIdx << " (main)\n";

        *log.stream << "\n[2. ПУЛ КОНСТАНТ (" << mod.constants.size() << ")]\n";
        for (size_t i = 0; i < mod.constants.size(); ++i) {
            const auto& c = mod.constants[i];
            *log.stream << "  #" << std::setw(2) << std::setfill('0') << i
                        << " [" << std::left << std::setw(5) << std::setfill(' ') << typeName(c.type) << "] = ";
            if (c.type == ByteCode::ValueType::STR) {
                *log.stream << "'" << c.strVal << "'\n";
            }
            else if (c.type == ByteCode::ValueType::CHAR) {
                *log.stream << "'" << static_cast<char>(c.intVal) << "' (" << c.intVal << ")\n";
            }
            else {
                *log.stream << c.intVal << "\n";
            }
        }

        *log.stream << "\n[3. ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ MAIN (" << mod.globals.size() << ")]\n";
        for (size_t i = 0; i < mod.globals.size(); ++i) {
            *log.stream << "  glob[" << i << "] : " << typeName(mod.globals[i]) << "\n";
        }

        *log.stream << "\n[4. ТАБЛИЦА ФУНКЦИЙ (" << mod.functions.size() << ")]\n";
        for (size_t i = 0; i < mod.functions.size(); ++i) {
            const auto& fn = mod.functions[i];
            *log.stream << "  func[" << i << "] " << std::left << std::setw(20) << std::setfill(' ') << fn.name
                        << " | entryIp=" << std::setw(4) << fn.entryIp
                        << " | params=" << fn.paramCount
                        << " | locals=" << fn.localCount << "\n";
        }

        *log.stream << "\n[5. ТАБЛИЦА ИМПОРТА (" << mod.externals.size() << ")]\n";
        for (size_t i = 0; i < mod.externals.size(); ++i) {
            const auto& ext = mod.externals[i];
            *log.stream << "  ext[" << i << "] " << ext.libPath << " -> " << ext.basName
                        << " (" << ext.mangledName << ") -> " << typeName(ext.retType) << "\n";
        }

        *log.stream << "\n[6. ИНСТРУКЦИИ БАЙТ-КОДА (" << mod.code.size() << ")]\n";
        for (size_t i = 0; i < mod.code.size(); ++i) {
            for (const auto& fn : mod.functions) {
                if (fn.entryIp == i) {
                    *log.stream << "\n--- " << fn.name << " ---\n";
                }
            }
            const auto& ins = mod.code[i];
            const uint8_t* raw = reinterpret_cast<const uint8_t*>(&ins);

            std::ostringstream hexBytes;
            hexBytes << std::uppercase << std::hex << std::setfill('0');
            for (int b = 0; b < 8; ++b) {
                hexBytes << std::setw(2) << static_cast<int>(raw[b]) << " ";
            }

            *log.stream << "  " << std::dec << std::setw(4) << std::setfill('0') << i
                        << " | " << hexBytes.str()
                        << "| " << std::left << std::setw(12) << std::setfill(' ') << opName(ins.op)
                        << ins.operand;

            if (ins.op == ByteCode::OpCode::PUSH_CONST && ins.operand >= 0 &&
                ins.operand < static_cast<int32_t>(mod.constants.size())) {
                const auto& c = mod.constants[ins.operand];
                if (c.type == ByteCode::ValueType::STR) {
                    *log.stream << "  ; '" << c.strVal << "'";
                }
                else {
                    *log.stream << "  ; val=" << c.intVal;
                }
            }
            else if (ins.op == ByteCode::OpCode::CALL && ins.operand >= 0 &&
                ins.operand < static_cast<int32_t>(mod.functions.size())) {
                *log.stream << "  ; " << mod.functions[ins.operand].name << "()";
            }
            else if (ins.op == ByteCode::OpCode::CALL_EXT && ins.operand >= 0 &&
                ins.operand < static_cast<int32_t>(mod.externals.size())) {
                *log.stream << "  ; " << mod.externals[ins.operand].basName << "()";
            }

            *log.stream << "\n";
        }
        *log.stream << "===========================================\n";
    }

    void Run(const LT::LexTable& lt, const IT::IdTable& it,
        const std::filesystem::path& sourcePath, Log::LOG& log) {
        GenState st{};
        st.lt = &lt;
        st.it = &it;

        BuildTables(st);

        int i = 0;
        while (i < lt.size) {
            char lex = lt.table[i].lexema[0];
            if (lex == LEX_SHORT && i + 2 < lt.size && lt.table[i + 1].lexema[0] == LEX_FUNCTION) {
                CompileFunction(st, i, false);
            }
            else if (lex == LEX_MAIN) {
                int closeBody = i + 1;
                int depth = 0;
                while (closeBody < lt.size) {
                    if (lt.table[closeBody].lexema[0] == LEX_LEFTBRACE) depth++;
                    else if (lt.table[closeBody].lexema[0] == LEX_RIGHTBRACE && --depth == 0) break;
                    closeBody++;
                }
                i = closeBody + 1;
            }
            else {
                i++;
            }
        }

        i = 0;
        while (i < lt.size) {
            if (lt.table[i].lexema[0] == LEX_MAIN) {
                CompileFunction(st, i, true);
                break;
            }
            i++;
        }

        std::filesystem::path bvmPath = sourcePath;
        bvmPath.replace_extension(L".bvm");

        Serialize(st.mod, bvmPath);
        DumpHexListing(bvmPath, log);
        DumpDisasm(st.mod, log);
    }
}
