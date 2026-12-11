.586
.model flat, stdcall
includelib kernel32.lib     ; Р?Р?С?С?Р?Р?Р?Р?Р? API Windows (Р?Р?Р?Р?С?С?Р?Р?Р?Р? Р?С?Р?С?Р?С?С?Р?, Р?Р?Р?Р?С?Р?Р?Р?Р? Р?Р?Р?С?Р?Р?Р?)
includelib msvcrt.lib       ; Р?С?Р?Р?Р?Р?С?С?Р?Р?С? Р?Р?Р?Р?Р?Р?С?Р?Р?Р? C (Р?Р?Р?Р?Р?Р?С?Р?С?Р? Р?Р?Р?Р?-Р?С?Р?Р?Р? Р? С?Р?Р?Р?С?Р? С? Р?Р?Р?С?С?С?С?)
includelib "StdLib.lib"

; --- Р?С?Р?Р?С?Р?Р? kernel32.lib (С?Р?С?Р?Р?Р?Р?Р?Р?Р? Р?С?Р?С?Р?С?С?Р?Р? Р? Р?Р?Р?С?Р?Р?С?С?) ---
ExitProcess PROTO :DWORD            ; Р?Р?Р?Р?С?С?Р?Р?Р?Р? Р?С?Р?Р?С?Р?Р?Р?С? С? Р?Р?Р?Р?Р? Р?Р?Р?Р?С?Р?С?Р?
SetConsoleCP PROTO :DWORD           ; Р?С?С?Р?Р?Р?Р?Р?Р? Р?Р?Р?Р?Р?Р?Р? С?С?С?Р?Р?Р?С?С? Р?Р?Р?Р?Р? (1251)
SetConsoleOutputCP PROTO :DWORD     ; Р?С?С?Р?Р?Р?Р?Р?Р? Р?Р?Р?Р?Р?Р?Р? С?С?С?Р?Р?Р?С?С? Р?С?Р?Р?Р?Р? (1251)

; --- Р?С?Р?Р?С?Р?Р? msvcrt.lib (С?Р?Р?Р?Р?С?Р?Р?Р?Р? C / cdecl Р?Р?С? Р?Р?Р?Р?Р?-Р?С?Р?Р?Р?Р? Р? Р?Р?Р?С?С?Р?) ---
printf PROTO C :VARARG              ; Р?Р?С?Р?Р?С?Р?С?Р?Р?Р?Р?Р?С?Р? Р?С?Р?Р?Р? Р? Р?Р?Р?С?Р?Р?С? (Р?Р?Р?С?Р?С?Р?С? print)
fgets  PROTO C :DWORD, :DWORD, :DWORD ; Р?С?Р?Р?Р?Р? Р?С?Р?Р? С?С?С?Р?Р?Р? Р?Р? Enter Р? Р?С?С?Р?С? (Р?С?Р?С?С?Р?Р? Р?С?С?Р?С?Р? Р? get)
sscanf PROTO C :VARARG              ; Р?Р?С?С?Р?Р?Р? С?Р?С?Р?Р? short Р?Р? Р?С?Р?С?Р?С?Р?Р?Р?Р?Р?Р? Р?С?С?Р?С?Р? Р? get
malloc PROTO C :DWORD               ; Р?С?Р?Р?Р?Р?Р?Р?Р? 256 Р?Р?Р?С? Р?Р?Р?С?С?Р? Р?Р?Р? С?С?С?Р?Р?С? Р?С?Р? Р?Р?Р?Р?Р? get
__acrt_iob_func PROTO C :DWORD      ; Р?Р?Р?С?С?Р?Р?Р?Р? Р?Р?С?Р?С?Р?Р?С?Р?С?Р? Р?Р?С?Р?Р?Р? stdin (Р?С?Р?Р?Р? С? 0)

; --- Р?Р?Р?С?Р?Р?Р? С?С?Р?Р?С?Р?Р? Р?Р? Р?Р?Р?Р?С?С?Р?С?Р?Р?Р?Р?Р?С?С? Р?Р?Р?Р?Р?Р?С?Р?Р? ---
_bas_s_pow_s_s PROTO :SDWORD, :SDWORD
_bas_t_itos_s PROTO :SDWORD
_bas_t_topolish_t PROTO :DWORD

.const
    EMPTY_STR BYTE 0
    fmt_out_s BYTE "%hd", 10, 0     ; Р?Р?С?Р?Р?С? Р?С?Р?Р?Р?Р? short (printf)
    fmt_out_c BYTE "%c", 10, 0      ; Р?Р?С?Р?Р?С? Р?С?Р?Р?Р?Р? char (printf)
    fmt_out_t BYTE "%s", 10, 0      ; Р?Р?С?Р?Р?С? Р?С?Р?Р?Р?Р? string (printf)
    fmt_in_s  BYTE "%hd", 0         ; Р?Р?С?Р?Р?С? С?Р?Р?Р?Р?С?Р? short Р?Р? С?С?С?Р?Р?Р? (sscanf)
    V_$L1_0_RAW BYTE 83, 116, 100, 76, 105, 98, 0
    V_$L1_0 DWORD OFFSET V_$L1_0_RAW
    V_$L2_1 SDWORD -32768
    V_$L3_2 SDWORD 32767
    V_$L4_3 SDWORD 0
    V_$L5_4 SDWORD -127
    V_$L6_5_RAW BYTE 45, 45, 45, 32, 210, 229, 241, 242, 32, 247, 232, 241, 229, 235, 32, 232, 32, 227, 240, 224, 237, 232, 246, 32, 45, 45, 45, 0
    V_$L6_5 DWORD OFFSET V_$L6_5_RAW
    V_$L7_6 SDWORD -5
    V_$L8_7 SDWORD 10
    V_$L9_8 SDWORD 2
    V_$L10_9 SDWORD -3
    V_$L12_10 SDWORD 15
    V_$L13_11 SDWORD 240
    V_$L14_12_RAW BYTE 45, 45, 45, 32, 207, 238, 225, 232, 242, 238, 226, 251, 229, 32, 238, 239, 229, 240, 224, 246, 232, 232, 32, 45, 45, 45, 0
    V_$L14_12 DWORD OFFSET V_$L14_12_RAW
    V_$L16_13 SDWORD -2
    V_$L19_14 SDWORD -1
    V_$L20_15 SDWORD 1
    V_$L31_16 SDWORD 6
    V_$L33_17_RAW BYTE 102, 105, 98, 40, 54, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 56, 41, 32, 61, 32, 0
    V_$L33_17 DWORD OFFSET V_$L33_17_RAW
    V_$L34_18_RAW BYTE 102, 105, 98, 40, 49, 48, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 53, 53, 41, 32, 61, 32, 0
    V_$L34_18 DWORD OFFSET V_$L34_18_RAW
    V_$L36_19 DWORD 90
    V_$L37_20_RAW BYTE 209, 232, 236, 226, 238, 235, 58, 32, 0
    V_$L37_20 DWORD OFFSET V_$L37_20_RAW
    V_$L38_21_RAW BYTE 207, 232, 245, 237, 232, 32, 232, 236, 255, 32, 254, 231, 229, 240, 224, 32, 225, 235, 255, 242, 252, 0
    V_$L38_21 DWORD OFFSET V_$L38_21_RAW
    V_$L40_22 SDWORD 5
    V_$L41_23_RAW BYTE 50, 32, 226, 32, 241, 242, 229, 239, 229, 237, 232, 32, 53, 32, 61, 32, 0
    V_$L41_23 DWORD OFFSET V_$L41_23_RAW
    V_$L42_24 SDWORD -42
    V_$L43_25_RAW BYTE 215, 232, 241, 235, 238, 32, 226, 32, 241, 242, 240, 238, 234, 243, 58, 32, 0
    V_$L43_25 DWORD OFFSET V_$L43_25_RAW
    V_$L44_26 SDWORD 26
    V_$L48_27_RAW BYTE 200, 242, 238, 227, 32, 226, 235, 238, 230, 229, 237, 237, 251, 245, 32, 246, 232, 234, 235, 238, 226, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 57, 41, 58, 32, 0
    V_$L48_27 DWORD OFFSET V_$L48_27_RAW
    V_$L49_28_RAW BYTE 212, 224, 234, 242, 238, 240, 232, 224, 235, 32, 53, 32, 61, 32, 0
    V_$L49_28 DWORD OFFSET V_$L49_28_RAW
    V_$L50_29_RAW BYTE 40, 97, 32, 43, 32, 98, 41, 32, 42, 32, 40, 99, 32, 45, 32, 50, 41, 0
    V_$L50_29 DWORD OFFSET V_$L50_29_RAW
    V_$L51_30_RAW BYTE 73, 116, 10, 115, 32, 111, 107, 0
    V_$L51_30 DWORD OFFSET V_$L51_30_RAW
    V_$L52_31_RAW BYTE 116, 101, 115, 116, 49, 32, 61, 32, 0
    V_$L52_31 DWORD OFFSET V_$L52_31_RAW
    V_$L53_32_RAW BYTE 50, 32, 61, 32, 0
    V_$L53_32 DWORD OFFSET V_$L53_32_RAW
    V_$L54_33_RAW BYTE 104, 117, 105, 32, 110, 97, 32, 61, 32, 0
    V_$L54_33 DWORD OFFSET V_$L54_33_RAW

.data
    V_user_num_60 SDWORD 0
    V_symbol_61 DWORD 0
    V_str_num_62 DWORD OFFSET EMPTY_STR
    V_user_name_63 SDWORD 0
    V_powered_64 SDWORD 0
    V_r1_65 SDWORD 0
    V_r2_66 SDWORD 0
    V_r3_67 SDWORD 0
    V_r4_68 SDWORD 0
    V_test1_69 SDWORD 0
    V_test2_70 DWORD 0
    V_test3_71 DWORD OFFSET EMPTY_STR

.code

F_test_numbers_34 PROC
    LOCAL V_min_val_35:SDWORD
    LOCAL V_max_val_36:SDWORD
    LOCAL V_zero_val_37:SDWORD
    LOCAL V_hex_val_38:SDWORD
    LOCAL V_calc_39:SDWORD

    mov V_min_val_35, 0
    mov V_max_val_36, 0
    mov V_zero_val_37, 0
    mov V_hex_val_38, 0
    mov V_calc_39, 0

    mov eax, V_$L2_1
    movsx eax, ax
    mov V_min_val_35, eax
    mov eax, V_$L3_2
    movsx eax, ax
    mov V_max_val_36, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_zero_val_37, eax
    mov eax, V_$L5_4
    movsx eax, ax
    mov V_hex_val_38, eax
    mov eax, V_$L6_5
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_min_val_35
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_max_val_36
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_zero_val_37
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_hex_val_38
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L7_6
    push eax
    mov eax, V_$L8_7
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    push eax
    mov eax, V_$L9_8
    push eax
    mov eax, V_$L10_9
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_calc_39, eax
    mov eax, V_calc_39
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_max_val_36
    push eax
    mov eax, V_$L3_2
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    jmp EXIT_F_test_numbers_34_1
EXIT_F_test_numbers_34_1:
    ret
F_test_numbers_34 ENDP

F_test_bitwise_40 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_a_41:SDWORD
    LOCAL V_b_42:SDWORD
    LOCAL V_res_and_43:SDWORD
    LOCAL V_res_or_44:SDWORD
    LOCAL V_res_not_45:SDWORD

    mov eax, P_ARG_0
    mov V_a_41, eax
    mov eax, P_ARG_1
    mov V_b_42, eax
    mov V_res_and_43, 0
    mov V_res_or_44, 0
    mov V_res_not_45, 0

    mov eax, V_a_41
    push eax
    mov eax, V_$L12_10
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_and_43, eax
    mov eax, V_b_42
    push eax
    mov eax, V_$L13_11
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_or_44, eax
    mov eax, V_a_41
    not ax
    movsx eax, ax
    movsx eax, ax
    mov V_res_not_45, eax
    mov eax, V_$L14_12
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_res_and_43
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_res_or_44
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_res_not_45
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_res_and_43
    push eax
    mov eax, V_res_or_44
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    push eax
    mov eax, V_$L4_3
    not ax
    movsx eax, ax
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    movsx eax, ax
    jmp EXIT_F_test_bitwise_40_2
EXIT_F_test_bitwise_40_2:
    ret
F_test_bitwise_40 ENDP

F_test_nested_while_46 PROC P_ARG_0:SDWORD
    LOCAL V_limit_47:SDWORD
    LOCAL V_i_48:SDWORD
    LOCAL V_j_49:SDWORD
    LOCAL V_total_50:SDWORD

    mov eax, P_ARG_0
    mov V_limit_47, eax
    mov V_i_48, 0
    mov V_j_49, 0
    mov V_total_50, 0

    mov eax, V_$L16_13
    movsx eax, ax
    mov V_i_48, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_total_50, eax
WHILE_START_4:
    mov eax, V_i_48
    push eax
    mov eax, V_limit_47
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
    mov eax, V_$L9_8
    movsx eax, ax
    mov V_j_49, eax
WHILE_START_8:
    mov eax, V_j_49
    push eax
    mov eax, V_$L19_14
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
    mov eax, V_total_50
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_total_50, eax
    mov eax, V_j_49
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_j_49, eax
    jmp WHILE_START_8
WHILE_END_9:
    mov eax, V_i_48
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_i_48, eax
    jmp WHILE_START_4
WHILE_END_5:
    mov eax, V_total_50
    movsx eax, ax
    jmp EXIT_F_test_nested_while_46_3
EXIT_F_test_nested_while_46_3:
    ret
F_test_nested_while_46 ENDP

F_factorial_51 PROC P_ARG_0:SDWORD
    LOCAL V_n_52:SDWORD
    LOCAL V_res_53:SDWORD

    mov eax, P_ARG_0
    mov V_n_52, eax
    mov V_res_53, 0

    mov eax, V_$L20_15
    movsx eax, ax
    mov V_res_53, eax
WHILE_START_13:
    mov eax, V_n_52
    push eax
    mov eax, V_$L20_15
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
    mov eax, V_n_52
    push eax
    mov eax, V_n_52
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_factorial_51
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_53, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_n_52, eax
    jmp WHILE_START_13
WHILE_END_14:
    mov eax, V_res_53
    movsx eax, ax
    jmp EXIT_F_factorial_51_12
EXIT_F_factorial_51_12:
    ret
F_factorial_51 ENDP

F_fib_54 PROC P_ARG_0:SDWORD
    LOCAL V_n_55:SDWORD
    LOCAL V_res_56:SDWORD

    mov eax, P_ARG_0
    mov V_n_55, eax
    mov V_res_56, 0

    mov eax, V_n_55
    movsx eax, ax
    mov V_res_56, eax
WHILE_START_18:
    mov eax, V_n_55
    push eax
    mov eax, V_$L20_15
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
    mov eax, V_n_55
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_54
    push eax
    mov eax, V_n_55
    push eax
    mov eax, V_$L9_8
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_54
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_56, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_n_55, eax
    jmp WHILE_START_18
WHILE_END_19:
    mov eax, V_res_56
    movsx eax, ax
    jmp EXIT_F_fib_54_17
EXIT_F_fib_54_17:
    ret
F_fib_54 ENDP

F_test_fib_57 PROC
    LOCAL V_f6_58:SDWORD
    LOCAL V_f10_59:SDWORD

    mov V_f6_58, 0
    mov V_f10_59, 0

    mov eax, V_$L31_16
    push eax
    call F_fib_54
    movsx eax, ax
    mov V_f6_58, eax
    mov eax, V_$L8_7
    push eax
    call F_fib_54
    movsx eax, ax
    mov V_f10_59, eax
    mov eax, V_$L33_17
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_f6_58
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L34_18
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_f10_59
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L4_3
    movsx eax, ax
    jmp EXIT_F_test_fib_57_22
EXIT_F_test_fib_57_22:
    ret
F_test_fib_57 ENDP

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_$L36_19
    mov V_symbol_61, eax
    mov eax, V_$L37_20
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_symbol_61
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L38_21
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_user_name_63
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L40_22
    push eax
    mov eax, V_$L9_8
    push eax
    call _bas_s_pow_s_s
    movsx eax, ax
    mov V_powered_64, eax
    mov eax, V_$L41_23
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_powered_64
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L42_24
    push eax
    call _bas_t_itos_s
    mov V_str_num_62, eax
    mov eax, V_$L43_25
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_str_num_62
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    call F_test_numbers_34
    movsx eax, ax
    mov V_r1_65, eax
    mov eax, V_$L40_22
    push eax
    mov eax, V_$L44_26
    push eax
    call F_test_bitwise_40
    movsx eax, ax
    mov V_r2_66, eax
    mov eax, V_$L20_15
    push eax
    call F_test_nested_while_46
    movsx eax, ax
    mov V_r3_67, eax
    mov eax, V_$L40_22
    push eax
    call F_factorial_51
    movsx eax, ax
    mov V_r4_68, eax
    call F_test_fib_57
    mov eax, V_$L48_27
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_r3_67
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L49_28
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_r4_68
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L50_29
    push eax
    call _bas_t_topolish_t
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L51_30
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    push 256
    call malloc
    add esp, 4
    mov BYTE PTR [eax], 0
    mov esi, eax
    push 0
    call __acrt_iob_func
    add esp, 4
    push eax
    push 256
    push esi
    call fgets
    add esp, 12
    mov edi, esi
TRIM_LOOP_24:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_25
    cmp al, 13
    je zeroTRIM_LOOP_24
    cmp al, 10
    je zeroTRIM_LOOP_24
    inc edi
    jmp TRIM_LOOP_24
zeroTRIM_LOOP_24:
    mov BYTE PTR [edi], 0
TRIM_DONE_25:
    mov V_test1_69, 0
    lea eax, V_test1_69
    push eax
    push OFFSET fmt_in_s
    push esi
    call sscanf
    add esp, 12
    movsx eax, WORD PTR V_test1_69
    mov V_test1_69, eax
    push 256
    call malloc
    add esp, 4
    mov BYTE PTR [eax], 0
    mov esi, eax
    push 0
    call __acrt_iob_func
    add esp, 4
    push eax
    push 256
    push esi
    call fgets
    add esp, 12
    mov edi, esi
TRIM_LOOP_26:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_27
    cmp al, 13
    je zeroTRIM_LOOP_26
    cmp al, 10
    je zeroTRIM_LOOP_26
    inc edi
    jmp TRIM_LOOP_26
zeroTRIM_LOOP_26:
    mov BYTE PTR [edi], 0
TRIM_DONE_27:
    movzx eax, BYTE PTR [esi]
    mov V_test2_70, eax
    push 256
    call malloc
    add esp, 4
    mov BYTE PTR [eax], 0
    mov esi, eax
    push 0
    call __acrt_iob_func
    add esp, 4
    push eax
    push 256
    push esi
    call fgets
    add esp, 12
    mov edi, esi
TRIM_LOOP_28:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_29
    cmp al, 13
    je zeroTRIM_LOOP_28
    cmp al, 10
    je zeroTRIM_LOOP_28
    inc edi
    jmp TRIM_LOOP_28
zeroTRIM_LOOP_28:
    mov BYTE PTR [edi], 0
TRIM_DONE_29:
    mov V_test3_71, esi
    mov eax, V_$L52_31
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_test1_69
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L53_32
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_test2_70
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L54_33
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_test3_71
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L4_3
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
