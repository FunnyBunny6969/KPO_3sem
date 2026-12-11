// Тест ошибки 201: Идентификатор слишком длинный
import 'StdLib';

short function long_name_func(){
    char abcdefghijklmnopqrstuvwxyABCDEFGHIJKLMNOPQRSTUVWXY;
    return 0;
}

main
{
    long_name_func();
    return 0;
};
