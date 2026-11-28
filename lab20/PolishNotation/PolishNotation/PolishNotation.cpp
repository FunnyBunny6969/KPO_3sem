#include "PolishNotation.h"
#include <iostream>
#include <vector>
#include <stack>

using namespace std;

namespace PN {

    int GetPriority(char lex)
    {
        switch (lex)
        {
        case LEX_LEFTHESIS:
        case LEX_RIGHTHESIS:
            return 0;
        case LEX_COMMA:
            return 1;
        case LEX_PLUS:
        case LEX_MINUS:
            return 2;
        case LEX_STAR:
        case LEX_DIRSLASH:
            return 3;
        default:
            return -1;
        }
    }

    struct StackItem {
        LT::Entry entry;
        bool isFunc = false;
    };

    bool PolishNotation(int lextable_pos, LT::LexTable& lextable, IT::IdTable& idtable)
    {
        stack<StackItem> st;
        vector<LT::Entry> out_buffer;

        // 1. Ищем конец выражения (точку с запятой)
        int end_pos = lextable_pos;
        while (end_pos < lextable.size && lextable.table[end_pos].lexema[0] != LEX_SEMICOLON)
        {
            end_pos++;
        }

        if (end_pos >= lextable.size) return false;

        // 2. Алгоритм сортировочной станции
        for (int i = lextable_pos; i < end_pos; ++i)
        {
            LT::Entry curr = lextable.table[i];
            char lex = curr.lexema[0];

            switch (lex)
            {
            case LEX_ID:
            case LEX_LITERAL:
            {
                // Если это вызов функции — кидаем в стек с флагом isFunc = true
                if (lex == LEX_ID && curr.idxTI != LT_TI_NULLIDX)
                {
                    IT::Entry itEntry = IT::GetEntry(idtable, curr.idxTI);
                    if (itEntry.idtype == IT::F)
                    {
                        st.push({ curr, true });
                        break;
                    }
                }
                // Обычная переменная или литерал сразу идут в выходной буфер
                out_buffer.push_back(curr);
                break;
            }

            case LEX_LEFTHESIS:
            {
                st.push({ curr, false });
                break;
            }

            case LEX_COMMA:
            {
                // Выталкиваем операторы до '('
                while (!st.empty() && st.top().entry.lexema[0] != LEX_LEFTHESIS)
                {
                    out_buffer.push_back(st.top().entry);
                    st.pop();
                }
                break;
            }

            case LEX_RIGHTHESIS:
            {
                // Выталкиваем операторы до '('
                while (!st.empty() && st.top().entry.lexema[0] != LEX_LEFTHESIS)
                {
                    out_buffer.push_back(st.top().entry);
                    st.pop();
                }

                if (st.empty()) return false; // Несогласованные скобки
                st.pop(); // Удаляем '('

                // Если под скобкой была функция — меняем её лексему на '@' и кидаем в буфер
                if (!st.empty() && st.top().isFunc)
                {
                    LT::Entry funcEntry = st.top().entry;
                    st.pop();

                    funcEntry.lexema[0] = LEX_FUNC_CALL; // '@' (idxTI остается от функции!)
                    out_buffer.push_back(funcEntry);
                }
                break;
            }

            case LEX_PLUS:
            case LEX_MINUS:
            case LEX_STAR:
            case LEX_DIRSLASH:
            {
                while (!st.empty() && !st.top().isFunc &&
                    GetPriority(st.top().entry.lexema[0]) >= GetPriority(lex))
                {
                    out_buffer.push_back(st.top().entry);
                    st.pop();
                }
                st.push({ curr, false });
                break;
            }

            default:
                return false;
            }
        }

        // 3. Очищаем стек
        while (!st.empty())
        {
            if (st.top().entry.lexema[0] == LEX_LEFTHESIS) return false;
            out_buffer.push_back(st.top().entry);
            st.pop();
        }

        // 4. Записываем результат в таблицу лексем, остаток забиваем '#'
        int out_idx = 0;
        for (int i = lextable_pos; i < end_pos; ++i)
        {
            if (out_idx < out_buffer.size())
            {
                lextable.table[i] = out_buffer[out_idx++];
            }
            else
            {
                lextable.table[i].lexema[0] = FILLER_CHAR; // '#'
                lextable.table[i].idxTI = LT_TI_NULLIDX;
                lextable.table[i].sn = lextable.table[end_pos].sn;
            }
        }

        return true;
    }

    void FindExpressions(LT::LexTable& lextable, IT::IdTable& idtable)
    {
        for (int i = 0; i < lextable.size; ++i)
        {
            char lex = lextable.table[i].lexema[0];

            // Пропускаем объявления функций (tfi... или dtfi...)
            if (lex == LEX_FUNCTION)
            {
                while (i < lextable.size && lextable.table[i].lexema[0] != LEX_RIGHTHESIS)
                {
                    i++;
                }
                continue;
            }

            int expr_start = -1;

            // Вариант 1: Присваивание (i = <выражение>;)
            if (lex == LEX_ID && i + 1 < lextable.size && lextable.table[i + 1].lexema[0] == LEX_EQUALS)
            {
                expr_start = i + 2;
            }
            // Вариант 2: return или print
            else if (lex == LEX_RETURN || lex == LEX_PRINT)
            {
                expr_start = i + 1;
            }

            if (expr_start != -1 && expr_start < lextable.size)
            {
                if (!PolishNotation(expr_start, lextable, idtable))
                {
                    cout << "Ошибка ПОЛИЗ в строке: " << lextable.table[i].sn << endl;
                }

                // Проматываем до точки с запятой
                while (i < lextable.size && lextable.table[i].lexema[0] != LEX_SEMICOLON)
                {
                    i++;
                }
            }
        }
    }
}
