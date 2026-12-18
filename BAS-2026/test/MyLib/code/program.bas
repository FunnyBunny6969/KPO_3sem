import '../MyLib';
: short   function str_len    (string         );
: string  function str_concat (string, string );
: char    function char_at    (string, short  );
: short   function rand_range (short,  short  );
: short   function pause_ms   (short          );

main
{
    string msg;
    msg = str_concat('Привет, ', 'BAS-2026!');
    print msg;
    print str_len(msg);
    print char_at(msg, 0);
    print rand_range(1, 100);
    pause_ms(500);
    return 0;
};
