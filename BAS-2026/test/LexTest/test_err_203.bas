// Тест ошибки 203: Незакрытая строковая константа
import 'StdLib';

main
{
    string s;
    s = 'Незакрытая строка;
    print s;
    return 0;
};
