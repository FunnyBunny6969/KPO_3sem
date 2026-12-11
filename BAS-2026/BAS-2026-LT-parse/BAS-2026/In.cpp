#include "In.h"
#include "Error.h"
#include <fstream>
#include <cstring>
#include <iostream>

using namespace std;

namespace In {

    // Таблица проверки символов
    static const int code_table[256] = IN_CODE_TABLE;

    IN getin(wchar_t infile[]) {
        IN result{};
        result.size = 0;
        result.lines = 1;  // Начинаем с 1 строки
        result.ignor = 0;

        // Выделяем память для текста
        result.text = new unsigned char[IN_MAX_LEN_TEXT];
        if (!result.text) {
            throw ERROR_THROW(110);
        }

        // Инициализация таблицы проверки символов
        for (int i = 0; i < 256; i++) {
            result.code[i] = code_table[i];
        }

        std::ifstream file(infile, std::ios::in | std::ios::binary);
        if (!file.is_open()) {
            delete[] result.text;
            throw ERROR_THROW(110);
        }

        unsigned char ch;
        int pos_in_line = 1;
        bool in_string = false;
        bool inComment = false;

        while (file.read(reinterpret_cast<char*>(&ch), 1)) {
            // Проверка на переполнение буфера
            if (result.size >= IN_MAX_LEN_TEXT - 1) {
                delete[] result.text;
                throw ERROR_THROW(114);
            }

            // 1. Конец строки — всегда сбрасывает и комментарий, и строковый режим
            if (ch == IN_CODE_ENDL) {
                int symbol_code = result.code[static_cast<unsigned char>(ch)];
                result.text[result.size++] = static_cast<unsigned char>(symbol_code);
                result.lines++;
                pos_in_line = 1;
                inComment = false;
                in_string = false;
                continue;
            }

            // 2. Если мы внутри комментария // — игнорируем ВСЁ (включая кавычки) до конца строки
            if (inComment) {
                result.ignor++;
                pos_in_line++;
                continue;
            }

            // 3. Проверка начала однострочного комментария // (только вне строк)
            if (!in_string && ch == '/') {
                if (file.peek() == '/') {
                    inComment = true;
                    result.ignor++;
                    pos_in_line++;
                    continue;
                }
            }

            // 4. Экранирование внутри строкового литерала (\' или \\)
            if (in_string && ch == '\\') {
                result.text[result.size++] = ch;
                pos_in_line++;
                int nextByte = file.peek();
                if (nextByte != EOF && nextByte != IN_CODE_ENDL && result.size < IN_MAX_LEN_TEXT - 1) {
                    unsigned char nextCh;
                    file.read(reinterpret_cast<char*>(&nextCh), 1);
                    result.text[result.size++] = nextCh;
                    pos_in_line++;
                }
                continue;
            }

            // 5. Обработка одинарной кавычки
            if (ch == '\'') {
                in_string = !in_string;
                result.text[result.size++] = ch;
                pos_in_line++;
                continue;
            }

            // 6. Внутри строкового литерала записываем символы как есть
            if (in_string) {
                result.text[result.size++] = ch;
                pos_in_line++;
            }
            else {
                int symbol_code = result.code[static_cast<unsigned char>(ch)];

                switch (symbol_code)
                {
                case IN::F:
                    delete[] result.text;
                    throw ERROR_THROW_IN(111, result.lines, pos_in_line);
                    break;

                case IN::T:
                    result.text[result.size++] = ch;
                    break;

                case IN::I:
                    result.ignor++;
                    break;

                case IN::R:
                    result.text[result.size++] = ' ';
                    result.text[result.size++] = ch;
                    result.text[result.size++] = ' ';
                    break;

                default:
                    result.text[result.size++] = static_cast<unsigned char>(symbol_code);
                    break;
                }

                pos_in_line++;
            }
        }

        result.text[result.size] = '\0';
        file.close();

        removeExtraSpacesFromResult(result);
        return result;
    }


    void removeExtraSpacesFromResult(IN& result) {
        std::string cleaned;
        bool in_string = false;
        bool last_was_space = false;
        bool at_line_start = true;

        for (int i = 0; i < result.size; i++) {
            unsigned char c = result.text[i];

            if (c == SEP) {
                cleaned += c;
                in_string = false;
                last_was_space = false;
                at_line_start = true;
                continue;
            }

            // Пропускаем экранированный символ \' или \\ внутри строки, чтобы не переключить in_string
            if (in_string && c == '\\' && i + 1 < result.size && result.text[i + 1] != SEP) {
                cleaned += c;
                cleaned += result.text[i + 1];
                i++;
                last_was_space = false;
                at_line_start = false;
                continue;
            }

            if (c == '\'') {
                in_string = !in_string;
                cleaned += c;
                last_was_space = false;
                at_line_start = false;
                continue;
            }

            if (in_string) {
                cleaned += c;
                last_was_space = false;
                at_line_start = false;
            }
            else {
                if (c == ' ' || c == '\t') {
                    if (!last_was_space && !cleaned.empty() && !at_line_start) {
                        cleaned += ' ';
                        last_was_space = true;
                    }
                }
                else {
                    cleaned += c;
                    last_was_space = false;
                    at_line_start = false;
                }
            }
        }

        for (int i = 0; i < static_cast<int>(cleaned.length()) && i < IN_MAX_LEN_TEXT - 1; i++) {
            result.text[i] = cleaned[i];
        }
        result.text[cleaned.length()] = '\0';
        result.size = static_cast<int>(cleaned.length());
    }
}
