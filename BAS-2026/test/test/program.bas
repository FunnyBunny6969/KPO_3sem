// Контрольный тест BAS-2026: граничные значения, вложенные while, битовые операции и унарный минус
import 'StdLib';

: short function power(short, short);
: string function itos(short);
: string function topolish(string);

// 1. Функция без параметров: тест граничных значений short, ведущих нулей и hex
short function test_numbers()
{
    short min_val;
    short max_val;
    short zero_val;
    short hex_val;

    // Границы 16-битного signed short (-32768 .. 32767) с ведущими нулями
    min_val = -00032768;
    max_val = 0032767;
    zero_val = -000;
    hex_val = -0x007F;

    print '--- Тест чисел и границ ---';
    print min_val;
    print max_val;
    print zero_val;
    print hex_val;

    // Слитные выражения без пробелов: проверка умного SplitIntoWords
    short calc;
    calc=-05+10-(2*-3);
    print calc;

    return max_val - 32767;
};

// 2. Функция с параметрами: побитовые операции (&&, ||, ~) по заданию
short function test_bitwise(short a, short b)
{
    short res_and;
    short res_or;
    short res_not;

    res_and = a && 0x0F;
    res_or  = b || 0xF0;
    res_not = ~a;

    print '--- Побитовые операции ---';
    print res_and;
    print res_or;
    print res_not;

    return (res_and || res_or) && ~0x00;
};

// 3. Вложенные циклы while (while внутри while) и унарный минус в условиях
short function test_nested_while(short limit)
{
    short i;
    short j;
    short total;

    i = -2;
    total = 0;

    // Внешний цикл с отрицательным стартом и сравнением
    while (i < limit)
    {
        j = 2;
        // Внутренний цикл с унарным минусом в условии
        while (j > -1)
        {
            total = total + 1;
            j = j - 1;
        };
        i = i + 1;
    };

    return total;
};

// 4. Рекурсивное вычисление факториала: fact(5) = 120
short function factorial(short n)
{
    short res;
    res = 1;

    while (n > 1)
    {
        res = n * factorial(n - 1);
        n = 0; // прерываем цикл после единственной итерации
    };

    return res;
};

// Ветвящаяся рекурсия: fib(0)=0, fib(1)=1, fib(6)=8, fib(10)=55
short function fib(short n)
{
    short res;
    res = n;

    while (n > 1)
    {
        res = fib(n - 1) + fib(n - 2);
        n = 0; // выход из while после 1 шага
    };

    return res;
};

short function test_fib()
{
    short f6;
    short f10;

    f6 = fib(6);
    f10 = fib(10);

    print 'fib(6) (ожидается 8) = ';
    print f6;

    print 'fib(10) (ожидается 55) = ';
    print f10;

    return 0;
};

// Тест вложенных циклов while, break и всех 6 операций сравнения (==, !=, <, >, <=, >=)
short function test_loops_and_cmp()
{
    short ok_count;
    short outer;
    short inner;

    ok_count = 0;

    print '=== Тест 1: Все 6 операций сравнения ===';

    // 1. Равно (==)
    while (5 == 5)
    {
        ok_count = ok_count + 1;
        break;
    };

    // 2. Не равно (!=)
    while (5 != 3)
    {
        ok_count = ok_count + 1;
        break;
    };

    // 3. Меньше (<)
    while (-10 < 0)
    {
        ok_count = ok_count + 1;
        break;
    };

    // 4. Больше (>)
    while (10 > -5)
    {
        ok_count = ok_count + 1;
        break;
    };

    // 5. Меньше или равно (<=) — проверка на равенстве
    while (7 <= 7)
    {
        ok_count = ok_count + 1;
        break;
    };

    // 6. Больше или равно (>=) — проверка на превосходстве
    while (8 >= 4)
    {
        ok_count = ok_count + 1;
        break;
    };

    // Ложное условие: не должно сработать ни разу
    while (10 <= 5)
    {
        ok_count = ok_count - 100;
        break;
    };

    print 'Пройдено сравнений (ожидается 6): ';
    print ok_count;

    print '=== Тест 2: Вложенные циклы while и break ===';
    outer = 1;
    while (outer <= 3)
    {
        inner = 1;
        while (inner <= 4)
        {
            // Прерываем внутренний цикл, когда inner станет больше 2
            while (inner > 2)
            {
                break;
            };
            while (inner == 3)
            {
                break;
            };

            // Считаем только при inner <= 2 (по 2 раза на каждую из 3 внешних итераций = 6)
            while (inner <= 2)
            {
                ok_count = ok_count + 1;
                break;
            };

            inner = inner + 1;
        };
        outer = outer + 1;
    };

    print 'Итоговый счётчик (ожидается 12): ';
    print ok_count;

    return ok_count;
};


// Главная функция программы
main
{
    short user_num;
    char symbol;
    string str_num;

    symbol = 'Z';
    print 'Символ: ';
    print symbol;

    // Ввод с клавиатуры 
    // print 'Введите число: ';
    // get user_num;
    short user_name;
    print 'Пихни имя юзера блять';
    //get user_name;
    print user_name;

    // Вызов стандартных библиотечных функций из задания (powerer и перевод числа в строку)
    short powerered;
    powerered = power(2, 5);
    print '2 в степени 5 = ';
    print powerered;

    str_num = itos(-0042);
    print 'Число в строку: ';
    print str_num;

    // Запуск всех тестовых функций
    short r1;
    short r2;
    short r3;
    short r4;

    r1 = test_numbers();
    r2 = test_bitwise(0x1A, 0x05);
    r3 = test_nested_while(1);
    r4 = factorial(5);
    test_fib();

    print 'Итог вложенных циклов (ожидается 9): ';
    print r3;

    print 'Факториал 5 = ';
    print r4;

    // Ну и польская запись по рофлу
    print topolish('(a + b) * (c - 2)');
    print 'It\ns ok';
    char test_char; test_char = '\n'; print test_char;

    short test1; char test2; string test3;
    //get test1; get test2; get test3;
    //print 'fgbfg fg bfgb \n us РУССИК000000000000000000000000000000000Й'; get test1; print test1; 
    //print '2 = '; get test2;  print test2; 
    //print 'hui na = '; get test3; print test3;

    test_loops_and_cmp();

    return 0;
};
