#pragma once
#include "Error.h"

#define NS(n)   GRB::Rule::Chain::N(n)
#define TS(n)   GRB::Rule::Chain::T(n)
#define ISNS(n) GRB::Rule::Chain::isN(n)

typedef short GRBALPHABET; // символы алфавита грамматики: терминалы > 0, нетерминалы < 0

namespace GRB
{
    struct Rule    // правило в грамматике Грейбах
    {
        GRBALPHABET nn;    // нетерминал (левый символ правила) < 0
        int iderror;       // идентификатор диагностического сообщения
        short size;        // количество цепочек - правых частей правила

        struct Chain    // цепочка (правая часть правила)
        {
            short size;        // длина цепочки
            GRBALPHABET* nt;   // цепочка терминалов (>0) и нетерминалов (<0)

            Chain()
            {
                size = 0;
                nt = nullptr;
            }

            Chain(
                short psize,    // количество символов в цепочке
                GRBALPHABET s, ...    // символы (терминал или нетерминал)
            );

            char* getChain(char* b) const;    // получить правую сторону правила

            static GRBALPHABET T(char t) { return GRBALPHABET(t); }
            static GRBALPHABET N(char n) { return -GRBALPHABET(n); }
            static bool isT(GRBALPHABET s) { return s > 0; }
            static bool isN(GRBALPHABET s) { return !isT(s); }
            static char alphabet_to_char(GRBALPHABET s) { return isT(s) ? char(s) : char(-s); }
        }*chains;    // массив цепочек - правых частей правила

        Rule()
        {
            nn = 0x00;
            iderror = 0;
            size = 0;
            chains = nullptr;
        }

        Rule(
            GRBALPHABET pnn,    // нетерминал (< 0)
            int iderror,        // идентификатор диагностического сообщения (Error)
            short psize,        // количество цепочек - правых частей правила
            Chain c, ...
        );

        char* getCRule(    // получить правило в виде N->цепочка (для распечатки)
            char* b,       // буфер
            short nchain   // номер цепочки (правой части) в правиле
        ) const;

        short getNextChain(   // получить следующую за j подходящую цепочку, вернуть ее номер или -1
            GRBALPHABET t,    // первый символ цепочки
            Rule::Chain& pchain,  // возвращаемая цепочка
            short j           // номер цепочки
        ) const;
    };

    struct Greibach  // грамматика Грейбах
    {
        short size;            // количество правил
        GRBALPHABET startN;    // стартовый символ
        GRBALPHABET stbottomT; // дно стека
        Rule* rules;           // множество правил

        Greibach()
        {
            size = 0;
            startN = 0;
            stbottomT = 0;
            rules = nullptr;
        }

        Greibach(
            GRBALPHABET pstartW,    // стартовый символ
            GRBALPHABET pstbottomT, // дно стека
            short psize,            // количество правил
            Rule r, ...             // правила
        );

        ~Greibach();
        Greibach(const Greibach&) = delete;
        Greibach& operator=(const Greibach&) = delete;

        short getRule(    // получить правило, возвращается номер правила или -1
            GRBALPHABET pnn,    // левый символ правила
            Rule& prule         // возвращаемое правило грамматики
        ) const;

        Rule getRule(short n) const;  // получить правило по номеру
    };

    const Greibach& getGreibach();  // получить грамматику
}
