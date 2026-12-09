// Тест ошибки 605: Ошибка в параметрах вызываемой функции
// Ошибка на строке 12: лишняя запятая перед закрывающей скобкой при вызове calc(5, )
import 'StdLib';

short function calc(short x)
{
    return x * 2;
};

main
{
    short r;
    r = calc(5, );
    print r;
    return 0;
};
