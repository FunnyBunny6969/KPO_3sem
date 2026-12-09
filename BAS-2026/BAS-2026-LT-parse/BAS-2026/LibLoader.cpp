#include "LibLoader.h"
#include <fstream>
#include <sstream>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <windows.h>

namespace LibLoader {

    namespace {
        struct ExternalFunc {
            std::string basName;
            IT::IDDATATYPE retType;
            std::vector<IT::IDDATATYPE> paramTypes;
        };

        uint32_t ReadBigEndian32(std::ifstream& f) {
            uint8_t b[4]{};
            f.read(reinterpret_cast<char*>(b), 4);
            if (!f) return 0;
            return (uint32_t(b[0]) << 24) |
                (uint32_t(b[1]) << 16) |
                (uint32_t(b[2]) << 8) |
                uint32_t(b[3]);
        }

        IT::IDDATATYPE CharToDataType(char c) {
            switch (c) {
            case 's': return IT::SHORT;
            case 'c': return IT::CHAR;
            case 't': return IT::STR;
            default:  return IT::UNDEF;
            }
        }

        // Разбор имени вида "__bas_s_pow_s_s@8" -> ExternalFunc
        bool ParseMangledName(const std::string& rawSym, ExternalFunc& outFunc) {
            std::string sym = rawSym;

            if (sym.rfind("__bas_", 0) == 0) {
                sym = sym.substr(1); // -> "_bas_s_pow_s_s@8"
            }
            if (sym.rfind("_bas_", 0) != 0) {
                return false;
            }

            size_t atPos = sym.find('@');
            std::string cleanName = (atPos != std::string::npos) ? sym.substr(0, atPos) : sym;

            // parts[0]="", parts[1]="bas", parts[2]=retType, parts[3]=basName, parts[4..]=paramTypes
            std::vector<std::string> parts;
            std::stringstream ss(cleanName);
            std::string token;
            while (std::getline(ss, token, '_')) {
                parts.push_back(token);
            }

            if (parts.size() < 4 || parts[2].size() != 1 || parts[3].empty()) {
                return false;
            }

            outFunc.retType = CharToDataType(parts[2][0]);
            if (outFunc.retType == IT::UNDEF) return false;

            outFunc.basName = parts[3];
            outFunc.paramTypes.clear();

            for (size_t i = 4; i < parts.size(); ++i) {
                if (parts[i].size() != 1) return false;
                IT::IDDATATYPE pt = CharToDataType(parts[i][0]);
                if (pt == IT::UNDEF) return false;
                outFunc.paramTypes.push_back(pt);
            }
            return true;
        }

        std::filesystem::path ResolveLibraryPath(const std::string& rawImportStr,
            const std::filesystem::path& /*sourceFilePath*/) {
            std::filesystem::path p(rawImportStr);
            if (!p.has_extension()) {
                p.replace_extension(".lib");
            }
            p.make_preferred();

            // 1. Если пользователь прописал явный путь (абсолютный или с директориями, например "C:/Libs/MyLib.lib" или "../MyLib.lib")
            if (p.is_absolute() || p.has_parent_path()) {
                return p; // Вернет точный путь как есть; если файла там нет -> кинет ошибку 300
            }
            
            // 2. Если указано только имя файла ("StdLib.lib" или "StdLib") -> ищем строго рядом с BAS-2026.exe
            wchar_t exeBuf[MAX_PATH]{};
            if (GetModuleFileNameW(NULL, exeBuf, MAX_PATH) > 0) {
                std::filesystem::path nearExe = std::filesystem::path(exeBuf).parent_path() / p;
                nearExe.make_preferred();
                return nearExe;
            }

            return p;
        }


        std::vector<ExternalFunc> ReadExportsFromLib(const std::filesystem::path& libPath, int line) {
            std::ifstream file(libPath, std::ios::binary);
            if (!file.is_open()) {
                throw ERROR_THROW_LINE(300, line); // Не удалось открыть файл импортируемой библиотеки
            }

            char magic[8]{};
            file.read(magic, 8);
            if (!file || std::string(magic, 8) != "!<arch>\n") {
                throw ERROR_THROW_LINE(301, line); // Некорректный формат файла библиотеки (ожидается COFF .lib)
            }

            char memberHeader[60]{};
            file.read(memberHeader, 60);
            if (!file) {
                throw ERROR_THROW_LINE(302, line); // Повреждена таблица символов в файле библиотеки
            }

            uint32_t memberSize = 0;
            try {
                std::string sizeStr(memberHeader + 48, 10);
                memberSize = static_cast<uint32_t>(std::stoul(sizeStr));
            }
            catch (...) {
                throw ERROR_THROW_LINE(302, line);
            }

            if (memberSize < 4) {
                throw ERROR_THROW_LINE(302, line);
            }

            uint32_t numSymbols = ReadBigEndian32(file);
            uint32_t offsetsBytes = numSymbols * 4;
            if (memberSize < 4 + offsetsBytes) {
                throw ERROR_THROW_LINE(302, line);
            }

            file.seekg(offsetsBytes, std::ios::cur);
            if (!file) {
                throw ERROR_THROW_LINE(302, line);
            }

            uint32_t stringTableSize = memberSize - 4 - offsetsBytes;
            std::vector<char> strBuf(stringTableSize);
            file.read(strBuf.data(), stringTableSize);
            if (!file) {
                throw ERROR_THROW_LINE(302, line);
            }

            std::vector<ExternalFunc> funcs;
            size_t pos = 0;
            for (uint32_t i = 0; i < numSymbols && pos < strBuf.size(); ++i) {
                std::string symName(&strBuf[pos]);
                pos += symName.size() + 1;

                ExternalFunc fn;
                if (ParseMangledName(symName, fn)) {
                    bool exists = std::any_of(funcs.begin(), funcs.end(),
                        [&](const ExternalFunc& f) { return f.basName == fn.basName; });
                    if (!exists) {
                        funcs.push_back(std::move(fn));
                    }
                }
            }

            return funcs;
        }
    }

    void ResolveImports(LT::LexTable& lexTable,
        IT::IdTable& idTable,
        const std::vector<std::string>& rawWords,
        const std::filesystem::path& sourceFilePath) {
        std::vector<std::string> loadedLibs;

        // 1. Сканируем директивы import "путь"; ('I' 'l' ';')
        for (int i = 0; i + 2 < lexTable.size; ++i) {
            if (lexTable.table[i].lexema[0] == LEX_IMPORT &&
                lexTable.table[i + 1].lexema[0] == LEX_LITERAL &&
                lexTable.table[i + 2].lexema[0] == LEX_SEMICOLON) {

                int litIdx = lexTable.table[i + 1].idxTI;
                int line = lexTable.table[i].sn;

                if (litIdx == TI_NULLIDX || idTable.table[litIdx].iddatatype != IT::STR) {
                    throw ERROR_THROW_LINE(300, line);
                }

                std::string rawPath(idTable.table[litIdx].value.vstr.str,
                    static_cast<unsigned char>(idTable.table[litIdx].value.vstr.len));

                std::filesystem::path resolvedLib = ResolveLibraryPath(rawPath, sourceFilePath);
                std::string resolvedStr = resolvedLib.string();

                if (std::find(loadedLibs.begin(), loadedLibs.end(), resolvedStr) != loadedLibs.end()) {
                    i += 2;
                    continue;
                }

                std::vector<ExternalFunc> funcs = ReadExportsFromLib(resolvedLib, line);
                loadedLibs.push_back(resolvedStr);

                // 2. Добавляем функции библиотеки в таблицу идентификаторов IT
                for (const auto& fn : funcs) {
                    if (fn.basName.length() >= ID_MAXSIZE) {
                        throw ERROR_THROW_LINE(201, line);
                    }

                    char idBuf[ID_REALSIZE]{};
                    strncpy_s(idBuf, ID_REALSIZE, fn.basName.c_str(), _TRUNCATE);

                    // Если функция с таким именем уже объявлена (в коде или другой либе) -> ошибка 303
                    if (IT::IsId(idTable, idBuf, GLOBAL_SCOPE) != TI_NULLIDX) {
                        throw ERROR_THROW_LINE(303, line);
                    }

                    IT::Entry entry{};
                    strncpy_s(entry.id, ID_REALSIZE, idBuf, _TRUNCATE);
                    entry.idtype = IT::F;
                    entry.iddatatype = fn.retType;
                    entry.value.vshort = TI_INT_DEFAULT;
                    entry.idxfirstLE = LT_TI_NULLIDX; // -1: признак внешней библиотечной функции
                    entry.scope = GLOBAL_SCOPE;

                    entry.func_meta.n_params = static_cast<int>(fn.paramTypes.size());
                    for (size_t p = 0; p < fn.paramTypes.size() && p < IT_MAX_PARAMS; ++p) {
                        entry.func_meta.params_types[p] = fn.paramTypes[p];
                    }

                    IT::Add(idTable, entry, false);
                }

                i += 2;
            }
        }

        // 3. Долинковка: связываем все неразрешенные вызовы LEX_ID (idxTI == LT_TI_NULLIDX) с IT по rawWords
        for (int i = 0; i < lexTable.size && i < static_cast<int>(rawWords.size()); ++i) {
            if (lexTable.table[i].lexema[0] == LEX_ID &&
                lexTable.table[i].idxTI == LT_TI_NULLIDX) {

                char idBuf[ID_REALSIZE]{};
                strncpy_s(idBuf, ID_REALSIZE, rawWords[i].c_str(), _TRUNCATE);

                int foundIdx = IT::IsId(idTable, idBuf, GLOBAL_SCOPE);
                if (foundIdx != TI_NULLIDX) {
                    lexTable.table[i].idxTI = foundIdx;
                }
            }
        }
    }
}
