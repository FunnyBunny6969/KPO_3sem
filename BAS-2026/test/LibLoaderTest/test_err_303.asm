.586
.model flat, stdcall
includelib kernel32.lib     ; Системное API Windows (завершение процесса, кодировка консоли)
includelib msvcrt.lib       ; Стандартная библиотека C (безопасный ввод-вывод и работа с памятью)
includelib "StdLib.lib"

; --- Функции kernel32.lib (управление процессом и консолью) ---
ExitProcess PROTO :DWORD            ; Завершение программы с кодом возврата
SetConsoleCP PROTO :DWORD           ; Установка кодовой страницы ввода (1251)
SetConsoleOutputCP PROTO :DWORD     ; Установка кодовой страницы вывода (1251)

; --- Функции msvcrt.lib (соглашение C / cdecl для ввода-вывода и памяти) ---
printf PROTO C :VARARG              ; Форматированный вывод в консоль (оператор print)
fgets  PROTO C :DWORD, :DWORD, :DWORD ; Чтение всей строки до Enter в буфер (очистка буфера в get)
sscanf PROTO C :VARARG              ; Парсинг числа short из прочитанного буфера в get
malloc PROTO C :DWORD               ; Выделение 256 байт памяти под строку при вводе get
__acrt_iob_func PROTO C :DWORD      ; Получение дескриптора потока stdin (вызов с 0)

; --- Внешние функции из импортированных библиотек ---

.const
    EMPTY_STR BYTE 0
    fmt_out_s BYTE "%hd", 10, 0     ; Формат вывода short (printf)
    fmt_out_c BYTE "%c", 10, 0      ; Формат вывода char (printf)
    fmt_out_t BYTE "%s", 10, 0      ; Формат вывода string (printf)
    fmt_in_s  BYTE "%hd", 0         ; Формат разбора short из строки (sscanf)
    V_$L1_0_RAW BYTE 83, 116, 100, 76, 105, 98, 0
    V_$L1_0 DWORD OFFSET V_$L1_0_RAW
    V_$L2_1 SDWORD 0

.data

.code

F_pow_2 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_a_3:SDWORD
    LOCAL V_b_4:SDWORD

    mov eax, P_ARG_0
    mov V_a_3, eax
    mov eax, P_ARG_1
    mov V_b_4, eax

    mov eax, V_a_3
    movsx eax, ax
    jmp EXIT_F_pow_2_1
EXIT_F_pow_2_1:
    ret
F_pow_2 ENDP

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_$L2_1
    movsx eax, ax
    jmp EXIT_main_2
EXIT_main_2:
    push 0
    call ExitProcess
main ENDP

RUNTIME_DIV_ZERO:
    push -1
    call ExitProcess

end main
