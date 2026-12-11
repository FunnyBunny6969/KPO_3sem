.586
.model flat, stdcall
includelib libucrt.lib
includelib kernel32.lib
includelib "StdLib.lib"

ExitProcess PROTO :DWORD
SetConsoleCP PROTO :DWORD
SetConsoleOutputCP PROTO :DWORD

_std_print_short PROTO :SDWORD
_std_print_char  PROTO :DWORD
_std_print_str   PROTO :DWORD
_std_input_short PROTO
_std_input_char  PROTO
_bas_s_pow_s_s PROTO :SDWORD, :SDWORD
_bas_t_itos_s PROTO :SDWORD
_bas_t_topolish_t PROTO :DWORD

.const
    EMPTY_STR BYTE 0
    V_L1_0_RAW BYTE 83, 116, 100, 76, 105, 98, 0
    V_L1_0 DWORD OFFSET V_L1_0_RAW
    V_L2_1 SDWORD 2986
    V_L3_2 SDWORD 0

.data
    V_a_3 SDWORD 0

.code

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_L2_1
    movsx eax, ax
    mov V_a_3, eax
    mov eax, V_a_3
    push eax
    call _std_print_short
    mov eax, V_L3_2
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
