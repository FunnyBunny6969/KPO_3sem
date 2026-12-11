// Тест ошибки 303: Конфликт имён (функция из библиотеки дублирует уже объявленную функцию)
short function pow(short a, short b)
{
    return a;
};

import 'StdLib';

main
{
    return 0;
};
