short function calc(short a, short b)
{
    return a + b;
};
main
{
    short a;
    short b;
    short r;
    a = 10;
    b = 3;
    r = calc(a, b);
    print r;
    string test_str; test_str = 's\0'; print test_str;
    return 0;
};
