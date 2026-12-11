#include "LibLoader.h"
#include <fstream>
#include <sstream>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <windows.h>

namespace LibLoader {

    namespace {
        // Описание одной экспортируемой функции из .lib, которую мы вытащили из таблицы символов
        struct ExternalFunc {
            std::string basName;
            IT::IDDATATYPE retType;
            std::vector<IT::IDDATATYPE> paramTypes;
        };

        // В COFF-архиве количество символов в первой секции (Linker Member) хранится в Big-Endian,
        // а у нас на x86 обычный Little-Endian — поэтому собираем число вручную по байтам.
        // Возвращаем bool, чтобы не путать ошибку чтения файла с реальным нулём символов.
        bool ReadBigEndian32(std::ifstream& f, uint32_t& out) {
            uint8_t b[4]{};
            f.read(reinterpret_cast<char*>(b), 4);
            if (!f) return false;
            out = (uint32_t(b[0]) << 24) |
                (uint32_t(b[1]) << 16) |
                (uint32_t(b[2]) << 8) |
                uint32_t(b[3]);
            return true;
        }

        // Переводим однобуквенный код типа из нашей схемы декорирования в тип таблицы идентификаторов
        IT::IDDATATYPE CharToDataType(char c) {
            switch (c) {
            case 's': return IT::SHORT;
            case 'c': return IT::CHAR;
            case 't': return IT::STR;
            default:  return IT::UNDEF;
            }
        }

        // Разбираем декорированное имя функции из .lib, например "__bas_s_pow_s_s@8" -> pow(short, short) : short
        // MSVC для stdcall в x86 вешает в начало лишнее подчеркивание и в конец "@размер_аргументов_в_байтах"
        bool ParseMangledName(const std::string& rawSym, ExternalFunc& outFunc) {
            std::string sym = rawSym;

            // Срезаем лишнее ведущее '_' от компилятора C++, чтобы осталось строго "_bas_..."
            if (sym.rfind("__bas_", 0) == 0) {
                sym = sym.substr(1);
            }
            // Чужие системные символы из стандартной библиотеки C/Windows нам не нужны — пропускаем
            if (sym.rfind("_bas_", 0) != 0) {
                return false;
            }

            // Отрезаем хвост "@8" / "@12" от соглашения stdcall
            size_t atPos = sym.find('@');
            std::string cleanName = (atPos != std::string::npos) ? sym.substr(0, atPos) : sym;

            // Режем строку по '_' -> parts[0]="", parts[1]="bas", parts[2]=тип_возврата, parts[3]=имя, parts[4..]=параметры
            std::vector<std::string> parts;
            std::stringstream ss(cleanName);
            std::string token;
            while (std::getline(ss, token, '_')) {
                parts.push_back(token);
            }

            // Минимум должно быть 4 части (даже если у функции 0 параметров), а тип возврата — ровно 1 буква
            if (parts.size() < 4 || parts[2].size() != 1 || parts[3].empty()) {
                return false;
            }

            outFunc.retType = CharToDataType(parts[2][0]);
            if (outFunc.retType == IT::UNDEF) return false;

            outFunc.basName = parts[3];
            outFunc.paramTypes.clear();

            // Дальше идут однобуквенные типы всех параметров по порядку
            for (size_t i = 4; i < parts.size(); ++i) {
                if (parts[i].size() != 1) return false;
                IT::IDDATATYPE pt = CharToDataType(parts[i][0]);
                if (pt == IT::UNDEF) return false;
                outFunc.paramTypes.push_back(pt);
            }
            return true;
        }

        // Ищем файл библиотеки:
        // Если в import указан путь (со слэшами или буквой диска) — берём его как есть.
        // Если указано просто имя ("StdLib" или "StdLib.lib") — ищем прямо в папке с нашим BAS-2026.exe,
        // чтобы не таскать .lib за собой по всем папкам с тестами.
        std::filesystem::path ResolveLibraryPath(const std::string& rawImportStr,
            const std::filesystem::path& /*sourceFilePath*/) {
            std::filesystem::path p(rawImportStr);
            if (!p.has_extension()) {
                p.replace_extension(".lib");
            }
            p.make_preferred();

            if (p.is_absolute() || p.has_parent_path()) {
                return p;
            }

            wchar_t exeBuf[MAX_PATH]{};
            if (GetModuleFileNameW(NULL, exeBuf, MAX_PATH) > 0) {
                std::filesystem::path nearExe = std::filesystem::path(exeBuf).parent_path() / p;
                nearExe.make_preferred();
                return nearExe;
            }

            return p;
        }

        // Парсим бинарный заголовок COFF-архива (.lib) и вытаскиваем все наши функции _bas_*
        std::vector<ExternalFunc> ReadExportsFromLib(const std::filesystem::path& libPath, int line) {
            std::ifstream file(libPath, std::ios::binary);
            if (!file.is_open()) {
                throw ERROR_THROW_LINE(300, line);
            }

            // Любой валидный .lib начинается с 8-байтной сигнатуры "!<arch>\n"
            char magic[8]{};
            file.read(magic, 8);
            if (!file || std::string(magic, 8) != "!<arch>\n") {
                throw ERROR_THROW_LINE(301, line);
            }

            // Сразу за сигнатурой идёт 60-байтный заголовок первого члена архива (First Linker Member).
            // В байтах [48..57] там текстом в ASCII записан размер этой секции в байтах.
            char memberHeader[60]{};
            file.read(memberHeader, 60);
            if (!file) {
                throw ERROR_THROW_LINE(302, line);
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

            // Первые 4 байта секции — количество экспортируемых символов в библиотеке
            uint32_t numSymbols = 0;
            if (!ReadBigEndian32(file, numSymbols)) {
                throw ERROR_THROW_LINE(302, line);
            }

            // Сразу после счётчика идёт таблица смещений (по 4 байта на каждый символ).
            // Считаем в uint64_t, чтобы на битом файле при огромном numSymbols не переполнить uint32_t.
            uint64_t offsetsBytes = static_cast<uint64_t>(numSymbols) * 4;
            if (static_cast<uint64_t>(memberSize) < 4 + offsetsBytes) {
                throw ERROR_THROW_LINE(302, line);
            }

            // Сами смещения нам не нужны — перепрыгиваем их сразу к таблице строк (именам символов)
            file.seekg(static_cast<std::streamoff>(offsetsBytes), std::ios::cur);
            if (!file) {
                throw ERROR_THROW_LINE(302, line);
            }

            // Вычитываем всю таблицу строк в память одним куском
            uint32_t stringTableSize = static_cast<uint32_t>(memberSize - 4 - offsetsBytes);
            std::vector<char> strBuf(stringTableSize);
            if (stringTableSize > 0) {
                file.read(strBuf.data(), stringTableSize);
                if (!file) {
                    throw ERROR_THROW_LINE(302, line);
                }
            }
            // Страхуемся нулём в конце буфера, чтобы std::string(&strBuf[pos]) не улетел за границу на битом файле
            strBuf.push_back(0);

            // Имена в таблице лежат подряд через '\0' — идём по ним и отбираем только функции вида _bas_*
            std::vector<ExternalFunc> funcs;
            size_t pos = 0;
            for (uint32_t i = 0; i < numSymbols && pos + 1 < strBuf.size(); ++i) {
                std::string symName(&strBuf[pos]);
                pos += symName.size() + 1;

                ExternalFunc fn;
                if (ParseMangledName(symName, fn)) {
                    // В .lib один и тот же символ может встречаться дважды (в первой и второй секции линкера) — не дублируем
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

        // Ищем в таблице лексем конструкцию import 'имя_библиотеки'; (коды лексем: I l ;)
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

                // Если эту библиотеку уже подключали выше в коде — второй раз не грузим
                if (std::find(loadedLibs.begin(), loadedLibs.end(), resolvedStr) != loadedLibs.end()) {
                    i += 2;
                    continue;
                }

                std::vector<ExternalFunc> funcs = ReadExportsFromLib(resolvedLib, line);
                loadedLibs.push_back(resolvedStr);
                // Регистрируем каждую найденную библиотечную функцию в глобальной области видимости IT
                for (const auto& fn : funcs) {
                    if (fn.basName.length() >= ID_MAXSIZE) {
                        throw ERROR_THROW_LINE(201, line);
                    }
                    char idBuf[ID_REALSIZE]{};
                    strncpy_s(idBuf, ID_REALSIZE, fn.basName.c_str(), _TRUNCATE);
                    // Если функция с таким именем уже есть в коде или другой библиотеке — ругаемся конфликтом имён
                    if (IT::IsId(idTable, idBuf, GLOBAL_SCOPE) != TI_NULLIDX) {
                        throw ERROR_THROW_LINE(303, line);
                    }
                    IT::Entry entry{};
                    strncpy_s(entry.id, ID_REALSIZE, idBuf, _TRUNCATE);
                    entry.idtype = IT::F;
                    entry.iddatatype = fn.retType;
                    entry.value.vshort = TI_INT_DEFAULT;
                    // idxfirstLE = -1 для CodeGen означает, что это внешняя функция (нужно генерить PROTO, а не тело)
                    entry.idxfirstLE = LT_TI_NULLIDX;
                    entry.external = true;
                    entry.scope = GLOBAL_SCOPE;
                    entry.func_meta.n_params = static_cast<int>(fn.paramTypes.size());
                    for (size_t p = 0; p < fn.paramTypes.size() && p < IT_MAX_PARAMS; ++p) {
                        entry.func_meta.params_types[p] = fn.paramTypes[p];
                    }
                    IT::Add(idTable, entry);
                }
                i += 2;
            }
        }
        // Пробегаем по таблице лексем и долинковываем вызовы библиотечных функций:
        // на этапе лексера их ещё не было в IT, поэтому в idxTI там лежало -1 (LT_TI_NULLIDX)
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