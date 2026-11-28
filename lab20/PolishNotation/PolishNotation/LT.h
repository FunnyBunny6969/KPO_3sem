#pragma once

#define LEXEMA_FIXSIZE 1           // фиксированный размер лексемы
#define LT_MAXSIZE 4096            // максимальное количество строк в таблице лексем
#define LT_TI_NULLIDX 0xffffffff   // нет элемента таблицы идентификаторов

#define LEX_INTEGER     't'   // лексема дл€ integer
#define LEX_STRING      't'   // лексема дл€ string
#define LEX_ID          'i'   // лексема дл€ идентификатора
#define LEX_LITERAL     'l'   // лексема дл€ литерала
#define LEX_FUNCTION    'f'   // лексема дл€ function
#define LEX_DECLARE     'd'   // лексема дл€ declare
#define LEX_RETURN      'r'   // лексема дл€ return
#define LEX_PRINT       'p'   // лексема дл€ print
#define LEX_SEMICOLON   ';'   // лексема дл€ ;
#define LEX_COMMA       ','   // лексема дл€ ,
#define LEX_LEFTBRACE   '{'   // лексема дл€ {
#define LEX_RIGHTBRACE  '}'   // лексема дл€ }
#define LEX_LEFTHESIS   '('   // лексема дл€ (
#define LEX_RIGHTHESIS  ')'   // лексема дл€ )
#define LEX_PLUS        '+'   // лексема дл€ +
#define LEX_MINUS       '-'   // лексема дл€ -
#define LEX_STAR        '*'   // лексема дл€ *
#define LEX_DIRSLASH    '/'   // лексема дл€ /

#define LEX_EQUALS      '='
#define LEX_MAIN        'm'
#define LEX_UNKNOWN     '?'

#define LEX_FUNC_CALL '@' // лексема вызова функции в ѕќЋ»«е



namespace LT    // таблица лексем
{
    struct Entry        // строка таблицы лексем
    {
        char lexema[LEXEMA_FIXSIZE];  // лексема
        int sn;                       // номер строки в исходном тексте
        int idxTI;                    // индекс в таблице идентификаторов или LT_TI_NULLIDX
    };

    struct LexTable     // экземпл€р таблицы лексем
    {
        int maxsize;                  // емкость таблицы лексем < LT_MAXSIZE
        int size;                     // текущий размер таблицы лексем < maxsize
        Entry* table;                 // массив строк таблицы лексем
    };

    LexTable Create(    // создать таблицу лексем
					int size          // емкость таблицы лексем < LT_MAXSIZE
					);

    void Add(           // добавить строку в таблицу лексем
			LexTable& lextable,       // экземпл€р таблицы лексем
			Entry entry               // строка таблицы лексем
			);

    Entry GetEntry(     // получить строку таблицы лексем
				LexTable& lextable,   // экземпл€р таблицы лексем
				int n                 // номер получаемой строки
				);

    void Delete(LexTable& lextable);  // удалить таблицу лексем (освободить пам€ть)
};




