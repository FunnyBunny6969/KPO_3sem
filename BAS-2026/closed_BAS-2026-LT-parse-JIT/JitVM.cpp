#include "JitVM.h"
#include <windows.h>
#include <dbghelp.h>
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include <cstring>
#include <stdexcept>

#pragma comment(lib, "dbghelp.lib")

namespace JitVM {

    namespace {
        // Системные обёртки для консоли и ошибки деления на 0 (__cdecl x86)
        void __cdecl RtPrintShort(int32_t val) {
            std::cout << static_cast<short>(val) << std::endl;
        }
        void __cdecl RtPrintChar(int32_t val) {
            std::cout << static_cast<char>(val) << std::endl;
        }
        void __cdecl RtPrintStr(const char* s) {
            std::cout << (s ? s : "") << std::endl;
        }
        int32_t __cdecl RtInputShort() {
            short x = 0;
            std::cin >> x;
            return x;
        }
        int32_t __cdecl RtInputChar() {
            char c = 0;
            std::cin >> c;
            return static_cast<unsigned char>(c);
        }
        void __cdecl RtDivZero() {
            std::cerr << "\n[JIT RUNTIME ERROR] Деление на ноль!\n";
            ExitProcess(static_cast<UINT>(-1));
        }

        template <typename T>
        void ReadPod(std::ifstream& f, T& out) {
            f.read(reinterpret_cast<char*>(&out), sizeof(T));
            if (!f) throw std::runtime_error("Ошибка чтения из .bvm");
        }

        std::string ReadString(std::ifstream& f) {
            uint16_t len = 0;
            ReadPod(f, len);
            std::string s(len, '\0');
            if (len > 0) {
                f.read(&s[0], len);
                if (!f) throw std::runtime_error("Ошибка чтения строки из .bvm");
            }
            return s;
        }

        // Генератор машинного кода x86 (32-bit)
        struct Emitter {
            std::vector<uint8_t> buf;

            void u8(uint8_t b) { buf.push_back(b); }
            void u32(uint32_t v) {
                for (int i = 0; i < 4; ++i) buf.push_back(static_cast<uint8_t>((v >> (i * 8)) & 0xFF));
            }
            void patch32(size_t pos, int32_t v) {
                std::memcpy(&buf[pos], &v, 4);
            }

            void push_eax() { u8(0x50); }
            void pop_eax() { u8(0x58); }
            void pop_ebx() { u8(0x5B); }

            // mov eax, imm32
            void mov_eax_imm32(uint32_t imm) {
                u8(0xB8); u32(imm);
            }

            // call addr (__cdecl x86)
            void call_abs(uint32_t addr) {
                mov_eax_imm32(addr);
                u8(0xFF); u8(0xD0); // call eax
            }
        };

        struct Reloc {
            size_t patchPos;
            size_t nextIpPos;
            uint32_t targetIp;
        };

        // Поиск адреса внешней функции из .bvm (через PDB/символы прилинкованного StaticLib или через DLL)
        uint32_t ResolveExternalSymbol(const ByteCode::ExtFuncDescriptor& ext, std::vector<HMODULE>& loadedLibs) {
            // 1. Поиск в символах текущего процесса (прилинкованный StaticLib / StdLib.lib)
            char symBuf[sizeof(SYMBOL_INFO) + MAX_SYM_NAME] = {};
            PSYMBOL_INFO pSym = reinterpret_cast<PSYMBOL_INFO>(symBuf);
            pSym->SizeOfStruct = sizeof(SYMBOL_INFO);
            pSym->MaxNameLen = MAX_SYM_NAME;

            if (SymFromName(GetCurrentProcess(), ext.mangledName.c_str(), pSym)) {
                return static_cast<uint32_t>(pSym->Address);
            }
            if (SymFromName(GetCurrentProcess(), ext.basName.c_str(), pSym)) {
                return static_cast<uint32_t>(pSym->Address);
            }

            // 2. Если это внешняя .dll — грузим через LoadLibraryA + GetProcAddress
            HMODULE hLib = LoadLibraryA(ext.libPath.c_str());
            if (hLib) {
                loadedLibs.push_back(hLib);
                FARPROC proc = GetProcAddress(hLib, ext.mangledName.c_str());
                if (!proc) proc = GetProcAddress(hLib, ext.basName.c_str());
                if (proc) return reinterpret_cast<uint32_t>(proc);
            }

            throw std::runtime_error("Не удалось найти внешнюю функцию: " + ext.mangledName + " (" + ext.libPath + ")");
        }
    }

    ByteCode::ProgramModule Deserialize(const std::filesystem::path& bvmPath) {
        std::ifstream f(bvmPath, std::ios::binary);
        if (!f.is_open()) {
            throw std::runtime_error("Не удалось открыть файл: " + bvmPath.string());
        }

        ByteCode::FileHeader hdr{};
        ReadPod(f, hdr);
        if (hdr.magic != ByteCode::BVM_MAGIC) {
            throw std::runtime_error("Неверная сигнатура .bvm (ожидается BVM1)");
        }

        ByteCode::ProgramModule mod{};
        mod.entryFuncIdx = hdr.entryFuncIdx;

        mod.constants.resize(hdr.constCount);
        for (uint32_t i = 0; i < hdr.constCount; ++i) {
            ReadPod(f, mod.constants[i].type);
            if (mod.constants[i].type == ByteCode::ValueType::STR) {
                mod.constants[i].strVal = ReadString(f);
            }
            else {
                ReadPod(f, mod.constants[i].intVal);
            }
        }

        mod.globals.resize(hdr.globalCount);
        for (uint32_t i = 0; i < hdr.globalCount; ++i) {
            ReadPod(f, mod.globals[i]);
        }

        mod.functions.resize(hdr.funcCount);
        for (uint32_t i = 0; i < hdr.funcCount; ++i) {
            mod.functions[i].name = ReadString(f);
            ReadPod(f, mod.functions[i].entryIp);
            ReadPod(f, mod.functions[i].paramCount);
            ReadPod(f, mod.functions[i].localCount);
        }

        mod.externals.resize(hdr.extCount);
        for (uint32_t i = 0; i < hdr.extCount; ++i) {
            mod.externals[i].libPath = ReadString(f);
            mod.externals[i].basName = ReadString(f);
            mod.externals[i].mangledName = ReadString(f);
            ReadPod(f, mod.externals[i].retType);
            uint8_t pCount = 0;
            ReadPod(f, pCount);
            mod.externals[i].paramTypes.resize(pCount);
            for (uint8_t p = 0; p < pCount; ++p) {
                ReadPod(f, mod.externals[i].paramTypes[p]);
            }
        }

        mod.code.resize(hdr.codeCount);
        if (hdr.codeCount > 0) {
            f.read(reinterpret_cast<char*>(mod.code.data()),
                hdr.codeCount * sizeof(ByteCode::Instruction));
            if (!f) throw std::runtime_error("Ошибка чтения кода из .bvm");
        }

        return mod;
    }

    int Run(const ByteCode::ProgramModule& mod) {
        if (mod.code.empty()) return 0;
        static_assert(sizeof(void*) == 4, "BAS-JIT должен быть собран под x86 (Win32)!");

        // Инициализируем таблицу символов для динамического поиска функций StaticLib по mangledName
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
        SymInitialize(GetCurrentProcess(), nullptr, TRUE);

        // 1. Память под глобальные переменные
        std::vector<int32_t> globals(mod.globals.size(), 0);
        for (size_t i = 0; i < mod.globals.size(); ++i) {
            if (mod.globals[i] == ByteCode::ValueType::STR) {
                globals[i] = reinterpret_cast<int32_t>("");
            }
        }

        // 2. Динамический поиск адресов всех функций из таблицы externals
        std::vector<HMODULE> loadedLibs;
        std::vector<uint32_t> extAddrs(mod.externals.size(), 0);
        for (size_t i = 0; i < mod.externals.size(); ++i) {
            extAddrs[i] = ResolveExternalSymbol(mod.externals[i], loadedLibs);
        }

        // 3. Трансляция байт-кода в машинные инструкции x86
        Emitter em;
        std::vector<size_t> ipToOffset(mod.code.size() + 1, 0);
        std::vector<Reloc> relocs;

        // Входная точка JIT: пролог -> call main -> эпилог
        uint32_t mainEntryIp = mod.functions[mod.entryFuncIdx].entryIp;
        em.u8(0x55);                         // push ebp
        em.u8(0x89); em.u8(0xE5);            // mov ebp, esp
        em.u8(0xE8);                         // call main
        size_t mainCallPatch = em.buf.size();
        em.u32(0);
        size_t mainCallNext = em.buf.size();
        relocs.push_back({ mainCallPatch, mainCallNext, mainEntryIp });
        em.u8(0x89); em.u8(0xEC);            // mov esp, ebp
        em.u8(0x5D);                         // pop ebp
        em.u8(0xC3);                         // ret

        for (uint32_t ip = 0; ip < mod.code.size(); ++ip) {
            ipToOffset[ip] = em.buf.size();

            // Если с этого ip начинается пользовательская функция -> x86 ПРОЛОГ
            for (const auto& fn : mod.functions) {
                if (fn.entryIp == ip) {
                    em.u8(0x55);                         // push ebp
                    em.u8(0x89); em.u8(0xE5);            // mov ebp, esp
                    uint32_t frameBytes = static_cast<uint32_t>(fn.localCount) * 4;
                    if (frameBytes > 0) {
                        em.u8(0x81); em.u8(0xEC);        // sub esp, frameBytes
                        em.u32(frameBytes);
                    }
                    // Копируем аргументы со стека в локальные слоты [ebp - (p+1)*4]
                    // На входе: [ebp]=old_ebp, [ebp+4]=retAddr, [ebp+8]=argN-1 ...
                    for (int p = 0; p < fn.paramCount; ++p) {
                        int32_t argOffset = 8 + (fn.paramCount - 1 - p) * 4;
                        int32_t locOffset = -(p + 1) * 4;
                        em.u8(0x8B); em.u8(0x85); em.u32(static_cast<uint32_t>(argOffset)); // mov eax, [ebp+argOffset]
                        em.u8(0x89); em.u8(0x85); em.u32(static_cast<uint32_t>(locOffset)); // mov [ebp+locOffset], eax
                    }
                    break;
                }
            }

            const auto& ins = mod.code[ip];
            switch (ins.op) {
            case ByteCode::OpCode::PUSH_CONST: {
                const auto& c = mod.constants[ins.operand];
                uint32_t val = (c.type == ByteCode::ValueType::STR)
                    ? reinterpret_cast<uint32_t>(c.strVal.c_str())
                    : static_cast<uint32_t>(c.intVal);
                em.mov_eax_imm32(val);
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::PUSH_LOCAL: {
                int32_t off = -(ins.operand + 1) * 4;
                em.u8(0x8B); em.u8(0x85); em.u32(static_cast<uint32_t>(off)); // mov eax, [ebp+off]
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::POP_LOCAL: {
                int32_t off = -(ins.operand + 1) * 4;
                em.pop_eax();
                em.u8(0x89); em.u8(0x85); em.u32(static_cast<uint32_t>(off)); // mov [ebp+off], eax
                break;
            }
            case ByteCode::OpCode::PUSH_GLOB: {
                uint32_t addr = reinterpret_cast<uint32_t>(&globals[ins.operand]);
                em.mov_eax_imm32(addr);
                em.u8(0x8B); em.u8(0x00); // mov eax, [eax]
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::POP_GLOB: {
                uint32_t addr = reinterpret_cast<uint32_t>(&globals[ins.operand]);
                em.mov_eax_imm32(addr);
                em.pop_ebx();
                em.u8(0x89); em.u8(0x18); // mov [eax], ebx
                break;
            }
            case ByteCode::OpCode::ADD:
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x01); em.u8(0xD8);       // add ax, bx
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::SUB:
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x29); em.u8(0xD8);       // sub ax, bx
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::MUL:
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x0F); em.u8(0xAF); em.u8(0xC3); // imul ax, bx
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::DIV:
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x85); em.u8(0xDB);       // test bx, bx
                em.u8(0x75); em.u8(0x07);                   // jnz +7 (пропуск 5 байт mov + 2 байта call)
                em.mov_eax_imm32(reinterpret_cast<uint32_t>(&RtDivZero)); // 5 байт
                em.u8(0xFF); em.u8(0xD0);                   // call eax (2 байта)
                em.u8(0x66); em.u8(0x99);                   // cwd
                em.u8(0x66); em.u8(0xF7); em.u8(0xFB);       // idiv bx
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::NEG:
                em.pop_eax();
                em.u8(0x66); em.u8(0xF7); em.u8(0xD8);       // neg ax
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::BIT_NOT:
                em.pop_eax();
                em.u8(0x66); em.u8(0xF7); em.u8(0xD0);       // not ax
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::BIT_AND:
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x21); em.u8(0xD8);       // and ax, bx
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::BIT_OR:
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x09); em.u8(0xD8);       // or ax, bx
                em.u8(0x0F); em.u8(0xBF); em.u8(0xC0);       // movsx eax, ax
                em.push_eax();
                break;
            case ByteCode::OpCode::CMP_EQ:
            case ByteCode::OpCode::CMP_NE:
            case ByteCode::OpCode::CMP_LT:
            case ByteCode::OpCode::CMP_GT:
            case ByteCode::OpCode::CMP_LE:
            case ByteCode::OpCode::CMP_GE: {
                em.pop_ebx(); em.pop_eax();
                em.u8(0x66); em.u8(0x39); em.u8(0xD8);       // cmp ax, bx
                uint8_t setcc = 0x94;
                if (ins.op == ByteCode::OpCode::CMP_NE) setcc = 0x95;
                if (ins.op == ByteCode::OpCode::CMP_LT) setcc = 0x9C;
                if (ins.op == ByteCode::OpCode::CMP_GT) setcc = 0x9F;
                if (ins.op == ByteCode::OpCode::CMP_LE) setcc = 0x9E;
                if (ins.op == ByteCode::OpCode::CMP_GE) setcc = 0x9D;
                em.u8(0x0F); em.u8(setcc); em.u8(0xC0);      // setcc al
                em.u8(0x0F); em.u8(0xB6); em.u8(0xC0);       // movzx eax, al
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::JMP: {
                em.u8(0xE9);
                size_t p = em.buf.size();
                em.u32(0);
                relocs.push_back({ p, em.buf.size(), static_cast<uint32_t>(ins.operand) });
                break;
            }
            case ByteCode::OpCode::JZ: {
                em.pop_eax();
                em.u8(0x85); em.u8(0xC0);                    // test eax, eax
                em.u8(0x0F); em.u8(0x84);                    // jz rel32
                size_t p = em.buf.size();
                em.u32(0);
                relocs.push_back({ p, em.buf.size(), static_cast<uint32_t>(ins.operand) });
                break;
            }
            case ByteCode::OpCode::CALL: {
                const auto& fn = mod.functions[ins.operand];
                em.u8(0xE8);
                size_t p = em.buf.size();
                em.u32(0);
                relocs.push_back({ p, em.buf.size(), fn.entryIp });
                if (fn.paramCount > 0) {
                    em.u8(0x81); em.u8(0xC4);                // add esp, paramCount*4
                    em.u32(static_cast<uint32_t>(fn.paramCount) * 4);
                }
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::RET: {
                em.pop_eax();
                em.u8(0x89); em.u8(0xEC);                    // mov esp, ebp (ЭПИЛОГ)
                em.u8(0x5D);                                 // pop ebp
                em.u8(0xC3);                                 // ret
                break;
            }
            case ByteCode::OpCode::CALL_EXT: {
                // В __cdecl x86 аргументы уже лежат на стеке в нужном порядке (последний аргумент сверху)!
                // Просто вызываем функцию и чистим стек после неё (add esp, argc*4)
                const auto& ext = mod.externals[ins.operand];
                em.call_abs(extAddrs[ins.operand]);
                uint32_t argBytes = static_cast<uint32_t>(ext.paramTypes.size()) * 4;
                if (argBytes > 0) {
                    em.u8(0x81); em.u8(0xC4);                // add esp, argBytes
                    em.u32(argBytes);
                }
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::PRINT: {
                // Аргумент уже на вершине стека -> вызываем RtPrint* и чистим 4 байта
                auto vt = static_cast<ByteCode::ValueType>(ins.operand);
                if (vt == ByteCode::ValueType::STR)
                    em.call_abs(reinterpret_cast<uint32_t>(&RtPrintStr));
                else if (vt == ByteCode::ValueType::CHAR)
                    em.call_abs(reinterpret_cast<uint32_t>(&RtPrintChar));
                else
                    em.call_abs(reinterpret_cast<uint32_t>(&RtPrintShort));
                em.u8(0x83); em.u8(0xC4); em.u8(0x04);       // add esp, 4
                break;
            }
            case ByteCode::OpCode::INPUT: {
                auto vt = static_cast<ByteCode::ValueType>(ins.operand);
                if (vt == ByteCode::ValueType::CHAR)
                    em.call_abs(reinterpret_cast<uint32_t>(&RtInputChar));
                else
                    em.call_abs(reinterpret_cast<uint32_t>(&RtInputShort));
                em.push_eax();
                break;
            }
            case ByteCode::OpCode::HALT: {
                em.pop_eax();
                em.u8(0x89); em.u8(0xEC);                    // mov esp, ebp (ЭПИЛОГ)
                em.u8(0x5D);                                 // pop ebp
                em.u8(0xC3);                                 // ret
                break;
            }
            default:
                break;
            }
        }
        ipToOffset[mod.code.size()] = em.buf.size();
        for (const auto& r : relocs) {
            int32_t rel = static_cast<int32_t>(ipToOffset[r.targetIp]) - static_cast<int32_t>(r.nextIpPos);
            em.patch32(r.patchPos, rel);
        }
        // 4. Выделяем исполняемую память в RAM и запускаем
        void* execMem = VirtualAlloc(nullptr, em.buf.size(), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
        if (!execMem) {
            throw std::runtime_error("VirtualAlloc не выделил память");
        }
        std::memcpy(execMem, em.buf.data(), em.buf.size());
        FlushInstructionCache(GetCurrentProcess(), execMem, em.buf.size());
        using JitMain = int32_t(__cdecl*)();
        int exitCode = static_cast<int>(reinterpret_cast<JitMain>(execMem)());
        VirtualFree(execMem, 0, MEM_RELEASE);
        for (HMODULE h : loadedLibs) FreeLibrary(h);
        SymCleanup(GetCurrentProcess());
        return exitCode;
    }
}