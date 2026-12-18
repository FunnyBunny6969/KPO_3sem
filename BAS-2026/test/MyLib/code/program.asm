.586
.model flat, stdcall
includelib kernel32.lib     ; Системное API Windows (завершение процесса, кодировка консоли)
includelib msvcrt.lib       ; Стандартная библиотека C (безопасный ввод-вывод и работа с памятью)
includelib "../MyLib"

; --- Функции kernel32.lib (управление процессом и консолью) ---
ExitProcess PROTO :DWORD            ; Завершение программы с кодом возврата
SetConsoleCP PROTO :DWORD           ; Установка кодовой страницы ввода (1251)
SetConsoleOutputCP PROTO :DWORD     ; Установка кодовой страницы вывода (1251)

; --- Функции msvcrt.lib (соглашение C / cdecl для ввода-вывода и памяти) ---
printf PROTO C :VARARG                 ; Форматированный вывод в консоль (оператор print)
fgets  PROTO C :DWORD, :DWORD, :DWORD  ; Чтение всей строки до Enter в буфер (очистка буфера в get)
sscanf PROTO C :VARARG                 ; Парсинг числа short из прочитанного буфера в get
malloc PROTO C :DWORD                  ; Выделение 256 байт памяти под строку при вводе get
__acrt_iob_func PROTO C :DWORD         ; Получение дескриптора потока stdin (вызов с 0)

; --- Внешние функции из импортированных библиотек ---
str_len PROTO :DWORD
str_concat PROTO :DWORD, :DWORD
char_at PROTO :DWORD, :SDWORD
rand_range PROTO :SDWORD, :SDWORD
pause_ms PROTO :SDWORD

.const
    EMPTY_STR BYTE 0
    fmt_out_s BYTE "%hd", 10, 0     ; Формат вывода short (printf)
    fmt_out_c BYTE "%c", 10, 0      ; Формат вывода char (printf)
    fmt_out_t BYTE "%s", 10, 0      ; Формат вывода string (printf)
    fmt_in_s  BYTE "%hd", 0         ; Формат разбора short из строки (sscanf)
    V_$L1_0_RAW BYTE 46, 46, 47, 77, 121, 76, 105, 98, 0
    V_$L1_0 DWORD OFFSET V_$L1_0_RAW
    V_$L2_1_RAW BYTE 207, 240, 232, 226, 229, 242, 44, 32, 0
    V_$L2_1 DWORD OFFSET V_$L2_1_RAW
    V_$L3_2_RAW BYTE 66, 65, 83, 45, 50, 48, 50, 54, 33, 0
    V_$L3_2 DWORD OFFSET V_$L3_2_RAW
    V_$L4_3 SDWORD 0
    V_$L5_4 SDWORD 1
    V_$L6_5 SDWORD 100
    V_$L7_6 SDWORD 500

.data
    V_msg_12 DWORD OFFSET EMPTY_STR

.code

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_$L3_2
    push eax
    mov eax, V_$L2_1
    push eax
    call str_concat
    mov V_msg_12, eax
    mov eax, V_msg_12
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_msg_12
    push eax
    call str_len
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L4_3
    push eax
    mov eax, V_msg_12
    push eax
    call char_at
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L6_5
    push eax
    mov eax, V_$L5_4
    push eax
    call rand_range
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L7_6
    push eax
    call pause_ms
    mov eax, V_$L4_3
    movsx eax, ax
    jmp EXIT_main_1
EXIT_main_1:
    push 0
    call ExitProcess
main ENDP

RUNTIME_DIV_ZERO:
    push -1
    call ExitProcess

end main
