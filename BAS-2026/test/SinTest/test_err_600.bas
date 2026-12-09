// Тест ошибки 600: Неверная структура программы
// Ошибка на строке 5: функция объявлена без ключевого слова 'function'
import 'StdLib';

short broken_structure(short x)
{
    return x + 1;
};

main
{
    short a;
    a = broken_structure(5);
    print a;
    return 0;
};
