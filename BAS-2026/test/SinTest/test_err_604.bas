// Тест ошибки 604: Ошибка в параметрах функции
// Ошибка на строке 5: не указан тип второго параметра 'b' при объявлении функции
import 'StdLib';

short function sum_nums(short a, b)
{
    return a + b;
};

main
{
    short r;
    r = sum_nums(2, 3);
    print r;
    return 0;
};
