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
    V_L2_1 SDWORD -32768
    V_L3_2 SDWORD 32767
    V_L4_3 SDWORD 0
    V_L5_4 SDWORD -127
    V_L6_5_RAW BYTE 45, 45, 45, 32, 210, 229, 241, 242, 32, 247, 232, 241, 229, 235, 32, 232, 32, 227, 240, 224, 237, 232, 246, 32, 45, 45, 45, 0
    V_L6_5 DWORD OFFSET V_L6_5_RAW
    V_L7_6 SDWORD -5
    V_L8_7 SDWORD 10
    V_L9_8 SDWORD 2
    V_L10_9 SDWORD -3
    V_L12_10 SDWORD 15
    V_L13_11 SDWORD 240
    V_L14_12_RAW BYTE 45, 45, 45, 32, 207, 238, 225, 232, 242, 238, 226, 251, 229, 32, 238, 239, 229, 240, 224, 246, 232, 232, 32, 45, 45, 45, 0
    V_L14_12 DWORD OFFSET V_L14_12_RAW
    V_L16_13 SDWORD -2
    V_L19_14 SDWORD -1
    V_L20_15 SDWORD 1
    V_L31_16 SDWORD 6
    V_L33_17_RAW BYTE 102, 105, 98, 40, 54, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 56, 41, 32, 61, 32, 0
    V_L33_17 DWORD OFFSET V_L33_17_RAW
    V_L34_18_RAW BYTE 102, 105, 98, 40, 49, 48, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 53, 53, 41, 32, 61, 32, 0
    V_L34_18 DWORD OFFSET V_L34_18_RAW
    V_L36_19 DWORD 90
    V_L37_20_RAW BYTE 209, 232, 236, 226, 238, 235, 58, 32, 0
    V_L37_20 DWORD OFFSET V_L37_20_RAW
    V_L39_21 SDWORD 5
    V_L40_22_RAW BYTE 50, 32, 226, 32, 241, 242, 229, 239, 229, 237, 232, 32, 53, 32, 61, 32, 0
    V_L40_22 DWORD OFFSET V_L40_22_RAW
    V_L41_23 SDWORD -42
    V_L42_24_RAW BYTE 215, 232, 241, 235, 238, 32, 226, 32, 241, 242, 240, 238, 234, 243, 58, 32, 0
    V_L42_24 DWORD OFFSET V_L42_24_RAW
    V_L43_25 SDWORD 26
    V_L47_26_RAW BYTE 200, 242, 238, 227, 32, 226, 235, 238, 230, 229, 237, 237, 251, 245, 32, 246, 232, 234, 235, 238, 226, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 57, 41, 58, 32, 0
    V_L47_26 DWORD OFFSET V_L47_26_RAW
    V_L48_27_RAW BYTE 212, 224, 234, 242, 238, 240, 232, 224, 235, 32, 53, 32, 61, 32, 0
    V_L48_27 DWORD OFFSET V_L48_27_RAW
    V_L49_28_RAW BYTE 40, 97, 32, 43, 32, 98, 41, 32, 42, 32, 40, 99, 32, 45, 32, 50, 41, 0
    V_L49_28 DWORD OFFSET V_L49_28_RAW
    V_L50_29_RAW BYTE 73, 116, 92, 48, 115, 32, 111, 107, 0
    V_L50_29 DWORD OFFSET V_L50_29_RAW

.data
    V_user_num_56 SDWORD 0
    V_symbol_57 DWORD 0
    V_str_num_58 DWORD OFFSET EMPTY_STR
    V_powered_59 SDWORD 0
    V_r1_60 SDWORD 0
    V_r2_61 SDWORD 0
    V_r3_62 SDWORD 0
    V_r4_63 SDWORD 0

.code

F_test_numbers_30 PROC
    LOCAL V_min_val_31:SDWORD
    LOCAL V_max_val_32:SDWORD
    LOCAL V_zero_val_33:SDWORD
    LOCAL V_hex_val_34:SDWORD
    LOCAL V_calc_35:SDWORD


    mov eax, V_L2_1
    movsx eax, ax
    mov V_min_val_31, eax
    mov eax, V_L3_2
    movsx eax, ax
    mov V_max_val_32, eax
    mov eax, V_L4_3
    movsx eax, ax
    mov V_zero_val_33, eax
    mov eax, V_L5_4
    movsx eax, ax
    mov V_hex_val_34, eax
    mov eax, V_L6_5
    push eax
    call _std_print_str
    mov eax, V_min_val_31
    push eax
    call _std_print_short
    mov eax, V_max_val_32
    push eax
    call _std_print_short
    mov eax, V_zero_val_33
    push eax
    call _std_print_short
    mov eax, V_hex_val_34
    push eax
    call _std_print_short
    mov eax, V_L7_6
    push eax
    mov eax, V_L8_7
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    push eax
    mov eax, V_L9_8
    push eax
    mov eax, V_L10_9
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_calc_35, eax
    mov eax, V_calc_35
    push eax
    call _std_print_short
    mov eax, V_max_val_32
    push eax
    mov eax, V_L3_2
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    jmp EXIT_F_test_numbers_30_1
EXIT_F_test_numbers_30_1:
    ret
F_test_numbers_30 ENDP

F_test_bitwise_36 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_a_37:SDWORD
    LOCAL V_b_38:SDWORD
    LOCAL V_res_and_39:SDWORD
    LOCAL V_res_or_40:SDWORD
    LOCAL V_res_not_41:SDWORD

    mov eax, P_ARG_0
    mov V_a_37, eax
    mov eax, P_ARG_1
    mov V_b_38, eax

    mov eax, V_a_37
    push eax
    mov eax, V_L12_10
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_and_39, eax
    mov eax, V_b_38
    push eax
    mov eax, V_L13_11
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_or_40, eax
    mov eax, V_a_37
    not ax
    movsx eax, ax
    movsx eax, ax
    mov V_res_not_41, eax
    mov eax, V_L14_12
    push eax
    call _std_print_str
    mov eax, V_res_and_39
    push eax
    call _std_print_short
    mov eax, V_res_or_40
    push eax
    call _std_print_short
    mov eax, V_res_not_41
    push eax
    call _std_print_short
    mov eax, V_res_and_39
    push eax
    mov eax, V_res_or_40
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    push eax
    mov eax, V_L4_3
    not ax
    movsx eax, ax
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    movsx eax, ax
    jmp EXIT_F_test_bitwise_36_2
EXIT_F_test_bitwise_36_2:
    ret
F_test_bitwise_36 ENDP

F_test_nested_while_42 PROC P_ARG_0:SDWORD
    LOCAL V_limit_43:SDWORD
    LOCAL V_i_44:SDWORD
    LOCAL V_j_45:SDWORD
    LOCAL V_total_46:SDWORD

    mov eax, P_ARG_0
    mov V_limit_43, eax

    mov eax, V_L16_13
    movsx eax, ax
    mov V_i_44, eax
    mov eax, V_L4_3
    movsx eax, ax
    mov V_total_46, eax
WHILE_START_4:
    mov eax, V_i_44
    push eax
    mov eax, V_limit_43
    mov ebx, eax
    pop eax
    cmp ax, bx
    jl CMP_TRUE_6
    mov eax, 0
    jmp CMP_DONE_7
CMP_TRUE_6:
    mov eax, 1
CMP_DONE_7:
    cmp ax, 0
    je WHILE_END_5
    mov eax, V_L9_8
    movsx eax, ax
    mov V_j_45, eax
WHILE_START_8:
    mov eax, V_j_45
    push eax
    mov eax, V_L19_14
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_10
    mov eax, 0
    jmp CMP_DONE_11
CMP_TRUE_10:
    mov eax, 1
CMP_DONE_11:
    cmp ax, 0
    je WHILE_END_9
    mov eax, V_total_46
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_total_46, eax
    mov eax, V_j_45
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_j_45, eax
    jmp WHILE_START_8
WHILE_END_9:
    mov eax, V_i_44
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_i_44, eax
    jmp WHILE_START_4
WHILE_END_5:
    mov eax, V_total_46
    movsx eax, ax
    jmp EXIT_F_test_nested_while_42_3
EXIT_F_test_nested_while_42_3:
    ret
F_test_nested_while_42 ENDP

F_factorial_47 PROC P_ARG_0:SDWORD
    LOCAL V_n_48:SDWORD
    LOCAL V_res_49:SDWORD

    mov eax, P_ARG_0
    mov V_n_48, eax

    mov eax, V_L20_15
    movsx eax, ax
    mov V_res_49, eax
WHILE_START_13:
    mov eax, V_n_48
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_15
    mov eax, 0
    jmp CMP_DONE_16
CMP_TRUE_15:
    mov eax, 1
CMP_DONE_16:
    cmp ax, 0
    je WHILE_END_14
    mov eax, V_n_48
    push eax
    mov eax, V_n_48
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_factorial_47
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_49, eax
    mov eax, V_L4_3
    movsx eax, ax
    mov V_n_48, eax
    jmp WHILE_START_13
WHILE_END_14:
    mov eax, V_res_49
    movsx eax, ax
    jmp EXIT_F_factorial_47_12
EXIT_F_factorial_47_12:
    ret
F_factorial_47 ENDP

F_fib_50 PROC P_ARG_0:SDWORD
    LOCAL V_n_51:SDWORD
    LOCAL V_res_52:SDWORD

    mov eax, P_ARG_0
    mov V_n_51, eax

    mov eax, V_n_51
    movsx eax, ax
    mov V_res_52, eax
WHILE_START_18:
    mov eax, V_n_51
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_20
    mov eax, 0
    jmp CMP_DONE_21
CMP_TRUE_20:
    mov eax, 1
CMP_DONE_21:
    cmp ax, 0
    je WHILE_END_19
    mov eax, V_n_51
    push eax
    mov eax, V_L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_50
    push eax
    mov eax, V_n_51
    push eax
    mov eax, V_L9_8
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_50
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_52, eax
    mov eax, V_L4_3
    movsx eax, ax
    mov V_n_51, eax
    jmp WHILE_START_18
WHILE_END_19:
    mov eax, V_res_52
    movsx eax, ax
    jmp EXIT_F_fib_50_17
EXIT_F_fib_50_17:
    ret
F_fib_50 ENDP

F_test_fib_53 PROC
    LOCAL V_f6_54:SDWORD
    LOCAL V_f10_55:SDWORD


    mov eax, V_L31_16
    push eax
    call F_fib_50
    movsx eax, ax
    mov V_f6_54, eax
    mov eax, V_L8_7
    push eax
    call F_fib_50
    movsx eax, ax
    mov V_f10_55, eax
    mov eax, V_L33_17
    push eax
    call _std_print_str
    mov eax, V_f6_54
    push eax
    call _std_print_short
    mov eax, V_L34_18
    push eax
    call _std_print_str
    mov eax, V_f10_55
    push eax
    call _std_print_short
    mov eax, V_L4_3
    movsx eax, ax
    jmp EXIT_F_test_fib_53_22
EXIT_F_test_fib_53_22:
    ret
F_test_fib_53 ENDP

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_L36_19
    mov V_symbol_57, eax
    mov eax, V_L37_20
    push eax
    call _std_print_str
    mov eax, V_symbol_57
    push eax
    call _std_print_char
    mov eax, V_L39_21
    push eax
    mov eax, V_L9_8
    push eax
    call _bas_s_pow_s_s
    movsx eax, ax
    mov V_powered_59, eax
    mov eax, V_L40_22
    push eax
    call _std_print_str
    mov eax, V_powered_59
    push eax
    call _std_print_short
    mov eax, V_L41_23
    push eax
    call _bas_t_itos_s
    mov V_str_num_58, eax
    mov eax, V_L42_24
    push eax
    call _std_print_str
    mov eax, V_str_num_58
    push eax
    call _std_print_str
    call F_test_numbers_30
    movsx eax, ax
    mov V_r1_60, eax
    mov eax, V_L39_21
    push eax
    mov eax, V_L43_25
    push eax
    call F_test_bitwise_36
    movsx eax, ax
    mov V_r2_61, eax
    mov eax, V_L20_15
    push eax
    call F_test_nested_while_42
    movsx eax, ax
    mov V_r3_62, eax
    mov eax, V_L39_21
    push eax
    call F_factorial_47
    movsx eax, ax
    mov V_r4_63, eax
    call F_test_fib_53
    mov eax, V_L47_26
    push eax
    call _std_print_str
    mov eax, V_r3_62
    push eax
    call _std_print_short
    mov eax, V_L48_27
    push eax
    call _std_print_str
    mov eax, V_r4_63
    push eax
    call _std_print_short
    mov eax, V_L49_28
    push eax
    call _bas_t_topolish_t
    push eax
    call _std_print_str
    mov eax, V_L50_29
    push eax
    call _std_print_str
    mov eax, V_L4_3
    movsx eax, ax
    jmp EXIT_main_23
EXIT_main_23:
    push 0
    call ExitProcess
main ENDP

RUNTIME_DIV_ZERO:
    push -1
    call ExitProcess

end main
