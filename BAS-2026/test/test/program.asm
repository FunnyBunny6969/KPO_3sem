.586
.model flat, stdcall
includelib kernel32.lib     ; Системное API Windows (завершение процесса, кодировка консоли)
includelib msvcrt.lib       ; Стандартная библиотека C (безопасный ввод-вывод и работа с памятью)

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

.const
    EMPTY_STR BYTE 0
    fmt_out_s BYTE "%hd", 10, 0     ; Формат вывода short (printf)
    fmt_out_c BYTE "%c", 10, 0      ; Формат вывода char (printf)
    fmt_out_t BYTE "%s", 10, 0      ; Формат вывода string (printf)
    fmt_in_s  BYTE "%hd", 0         ; Формат разбора short из строки (sscanf)
    V_$L1_0 SDWORD 10
    V_$L2_1 SDWORD 3
    V_$L3_2 SDWORD 1
    V_$L4_3_RAW BYTE 115, 0, 0
    V_$L4_3 DWORD OFFSET V_$L4_3_RAW
    V_$L5_4 SDWORD 0

.data
    V_a_8 SDWORD 0
    V_b_9 SDWORD 0
    V_r_10 SDWORD 0
    V_test_str_11 DWORD OFFSET EMPTY_STR

.code

F_calc_5 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_a_6:SDWORD
    LOCAL V_b_7:SDWORD

    mov eax, P_ARG_0
    mov V_a_6, eax
    mov eax, P_ARG_1
    mov V_b_7, eax

    mov eax, V_a_6
    push eax
    mov eax, V_b_7
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    jmp EXIT_F_calc_5_1
EXIT_F_calc_5_1:
    ret
F_calc_5 ENDP

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_$L1_0
    movsx eax, ax
    mov V_a_8, eax
    mov eax, V_$L2_1
    movsx eax, ax
    mov V_b_9, eax
    mov eax, V_$L3_2
    push eax
    mov eax, V_a_8
    push eax
    call F_calc_5
    movsx eax, ax
    mov V_r_10, eax
    mov eax, V_r_10
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L4_3
    mov V_test_str_11, eax
    mov eax, V_test_str_11
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L5_4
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
