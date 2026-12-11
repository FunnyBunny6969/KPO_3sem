// Тест ошибки 723: Повторное объявление переменной или функции в одной области
import 'StdLib';

main
{
    short a;
    short a;
    a = 10;
    print a;
    return 0;
};
