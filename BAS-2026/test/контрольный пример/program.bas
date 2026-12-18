// =========================================================================
// Контрольный пример на языке BAS-2026 (Курсовой проект, Бурский А.С.)
// Демонстрация всех возможностей языка, типов данных и стандартной библиотеки
// =========================================================================

import 'StdLib';

// Прототипы функций стандартной библиотеки
: short function power(short, short);
: string function itos(short);
: string function topolish(string);

// 1. Рекурсивное вычисление чисел Фибоначчи и проверка унарных/бинарных операций
short function fib(short n)
{
    short res;
    res = n;

    while (n > 1)
    {
        res = fib(n - 1) + fib(n - 2);
        n = 0;
    };

    return res;
};

// 2. Вложенные циклы while, оператор break, побитовые операции (&&, ||, ~) и сравнения
short function calc_checksum(short limit, short mask)
{
    short outer;
    short inner;
    short acc;
    short filtered;

    outer = 1;
    acc = 0;

    while (outer <= limit)
    {
        inner = 1;
        while (inner <= 5)
        {
            while (inner > 3)
            {
                break;
            };

            while (inner <= 3)
            {
                // Побитовая фильтрация: инверсия (~), И (&&), ИЛИ (||)
                filtered = ((outer * 16 + inner) && ~mask) || 0x01;
                acc = acc + filtered;
                break;
            };

            inner = inner + 1;
        };
        outer = outer + 1;
    };

    return acc;
};

// 3. Проверка всех 6 операций сравнения (==, !=, <, >, <=, >=)
short function check_comparisons(short a, short b)
{
    short passed;
    passed = 0;

    while (a == a)  { passed = passed + 1; break; };
    while (a != b)  { passed = passed + 1; break; };
    while (b < a)   { passed = passed + 1; break; };
    while (a > b)   { passed = passed + 1; break; };
    while (b <= -5) { passed = passed + 1; break; };
    while (a >= 10) { passed = passed + 1; break; };

    return passed;
};

main
{
    // --- Объявление переменных всех поддерживаемых типов ---
    short dec_min;
    short hex_val;
    short expr_res;
    short fib_val;
    short pow_val;
    short cmp_ok;
    short chk_sum;
    short user_num;
    char grade;
    char user_char;
    string text_info;
    string num_as_str;
    string polish_res;
    string user_str;

    // --- 1. Литералы (десятичные, шестнадцатеричные, символьные, строковые с escape) ---
    dec_min = -00032768; dec_min = dec_min - 2;
    hex_val = -0x001A;
    grade = 'A';
    text_info = 'Проверка кириллицы, табуляции:\t[OK]\nПеренос строки выполнен!';

    print '=== 1. Тест типов данных и литералов ===';
    print text_info;
    print 'Символьная оценка: ';
    print grade;
    print 'Минимальный short (-32768): ';
    print dec_min;
    print 'Шестнадцатеричный литерал (-0x001A = -26): ';
    print hex_val;

    // --- 2. Сложные арифметические и побитовые выражения с приоритетами ---
    expr_res = (-05 + 15) * (0x04 - 2) + (~0xFE && 0x03) || 0x08;
    print '=== 2. Результат сложного выражения (ожидается 29) ===';
    print expr_res;

    // --- 3. Вызов функций стандартной библиотеки (power, itos, topolish) ---
    pow_val = power(2, 6);
    num_as_str = itos(pow_val);
    polish_res = topolish('(a + b) * (c - 2) / ~d');
    print '=== 3. Стандартная библиотека (power, itos, topolish) ===';
    print '2 в степени 6 (строкой через itos): ';
    print num_as_str;
    print 'Обратная польская запись: ';
    print polish_res;

    // --- 4. Рекурсия, сравнения и вложенные циклы ---
    fib_val = fib(7);
    cmp_ok = check_comparisons(10, -5);
    chk_sum = calc_checksum(3, 0x02);

    print '=== 4. Рекурсия, сравнения и вложенные циклы ===';
    print 'fib(7) (ожидается 13): ';
    print fib_val;
    print 'Пройдено сравнений (ожидается 6): ';
    print cmp_ok;
    print 'Контрольная сумма вложенных циклов (ожидается 333): ';
    print chk_sum;

    // --- 5. Интерактивный ввод из стандартного потока для всех типов (get) ---
    print '=== 5. Тест ввода (short, char, string) ===';
    print 'Введите целое число (short): ';
    get user_num;
    print 'Число + 10 = '; print user_num + 10;

    print 'Введите один символ (char): ';
    get user_char;
    print 'Символ: '; print user_char;

    print 'Введите строку с пробелами (string): ';
    get user_str;
    print 'Строка: '; print user_str;
    
    return 0;
};