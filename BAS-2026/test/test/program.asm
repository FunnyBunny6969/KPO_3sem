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
power PROTO :SDWORD, :SDWORD
itos PROTO :SDWORD
topolish PROTO :DWORD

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
    V_$L6_5_RAW BYTE 45, 45, 45, 32, 210, 229, 241, 242, 32, 247, 232, 241, 229, 235, 32, 232
        BYTE 32, 227, 240, 224, 237, 232, 246, 32, 45, 45, 45, 0
    V_$L6_5 DWORD OFFSET V_$L6_5_RAW
    V_$L7_6 SDWORD -5
    V_$L8_7 SDWORD 10
    V_$L9_8 SDWORD 2
    V_$L10_9 SDWORD -3
    V_$L12_10 SDWORD 15
    V_$L13_11 SDWORD 240
    V_$L14_12_RAW BYTE 45, 45, 45, 32, 207, 238, 225, 232, 242, 238, 226, 251, 229, 32, 238, 239
        BYTE 229, 240, 224, 246, 232, 232, 32, 45, 45, 45, 0
    V_$L14_12 DWORD OFFSET V_$L14_12_RAW
    V_$L16_13 SDWORD -2
    V_$L19_14 SDWORD -1
    V_$L20_15 SDWORD 1
    V_$L31_16 SDWORD 6
    V_$L33_17_RAW BYTE 102, 105, 98, 40, 54, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241
        BYTE 255, 32, 56, 41, 32, 61, 32, 0
    V_$L33_17 DWORD OFFSET V_$L33_17_RAW
    V_$L34_18_RAW BYTE 102, 105, 98, 40, 49, 48, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242
        BYTE 241, 255, 32, 53, 53, 41, 32, 61, 32, 0
    V_$L34_18 DWORD OFFSET V_$L34_18_RAW
    V_$L37_19_RAW BYTE 61, 61, 61, 32, 210, 229, 241, 242, 32, 49, 58, 32, 194, 241, 229, 32
        BYTE 54, 32, 238, 239, 229, 240, 224, 246, 232, 233, 32, 241, 240, 224, 226, 237
        BYTE 229, 237, 232, 255, 32, 61, 61, 61, 0
    V_$L37_19 DWORD OFFSET V_$L37_19_RAW
    V_$L38_20 SDWORD 5
    V_$L42_21 SDWORD 3
    V_$L44_22 SDWORD -10
    V_$L50_23 SDWORD 7
    V_$L53_24 SDWORD 8
    V_$L54_25 SDWORD 4
    V_$L58_26 SDWORD 100
    V_$L59_27_RAW BYTE 207, 240, 238, 233, 228, 229, 237, 238, 32, 241, 240, 224, 226, 237, 229, 237
        BYTE 232, 233, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 54, 41
        BYTE 58, 32, 0
    V_$L59_27 DWORD OFFSET V_$L59_27_RAW
    V_$L60_28_RAW BYTE 61, 61, 61, 32, 210, 229, 241, 242, 32, 50, 58, 32, 194, 235, 238, 230
        BYTE 229, 237, 237, 251, 229, 32, 246, 232, 234, 235, 251, 32, 119, 104, 105, 108
        BYTE 101, 32, 232, 32, 98, 114, 101, 97, 107, 32, 61, 61, 61, 0
    V_$L60_28 DWORD OFFSET V_$L60_28_RAW
    V_$L71_29_RAW BYTE 200, 242, 238, 227, 238, 226, 251, 233, 32, 241, 247, 184, 242, 247, 232, 234
        BYTE 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 49, 50, 41, 58
        BYTE 32, 0
    V_$L71_29 DWORD OFFSET V_$L71_29_RAW
    V_$L72_30 DWORD 90
    V_$L73_31_RAW BYTE 209, 232, 236, 226, 238, 235, 58, 32, 0
    V_$L73_31 DWORD OFFSET V_$L73_31_RAW
    V_$L74_32_RAW BYTE 207, 232, 245, 237, 232, 32, 232, 236, 255, 32, 254, 231, 229, 240, 224, 32
        BYTE 225, 235, 255, 242, 252, 0
    V_$L74_32 DWORD OFFSET V_$L74_32_RAW
    V_$L77_33_RAW BYTE 50, 32, 226, 32, 241, 242, 229, 239, 229, 237, 232, 32, 53, 32, 61, 32, 0
    V_$L77_33 DWORD OFFSET V_$L77_33_RAW
    V_$L78_34 SDWORD -42
    V_$L79_35_RAW BYTE 215, 232, 241, 235, 238, 32, 226, 32, 241, 242, 240, 238, 234, 243, 58, 32, 0
    V_$L79_35 DWORD OFFSET V_$L79_35_RAW
    V_$L80_36 SDWORD 26
    V_$L84_37_RAW BYTE 200, 242, 238, 227, 32, 226, 235, 238, 230, 229, 237, 237, 251, 245, 32, 246
        BYTE 232, 234, 235, 238, 226, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255
        BYTE 32, 57, 41, 58, 32, 0
    V_$L84_37 DWORD OFFSET V_$L84_37_RAW
    V_$L85_38_RAW BYTE 212, 224, 234, 242, 238, 240, 232, 224, 235, 32, 53, 32, 61, 32, 0
    V_$L85_38 DWORD OFFSET V_$L85_38_RAW
    V_$L86_39_RAW BYTE 40, 97, 32, 43, 32, 98, 41, 32, 42, 32, 40, 99, 32, 45, 32, 50
        BYTE 41, 0
    V_$L86_39 DWORD OFFSET V_$L86_39_RAW
    V_$L87_40_RAW BYTE 73, 116, 10, 115, 32, 111, 107, 0
    V_$L87_40 DWORD OFFSET V_$L87_40_RAW
    V_$L88_41_RAW BYTE 102, 103, 98, 102, 103, 32, 102, 103, 32, 98, 102, 103, 98, 32, 10, 32
        BYTE 117, 115, 32, 208, 211, 209, 209, 200, 202, 48, 48, 48, 48, 48, 48, 48
        BYTE 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 48
        BYTE 48, 48, 48, 48, 48, 48, 48, 48, 48, 48, 201, 0
    V_$L88_41 DWORD OFFSET V_$L88_41_RAW
    V_$L89_42_RAW BYTE 50, 32, 61, 32, 0
    V_$L89_42 DWORD OFFSET V_$L89_42_RAW
    V_$L90_43_RAW BYTE 104, 117, 105, 32, 110, 97, 32, 61, 32, 0
    V_$L90_43 DWORD OFFSET V_$L90_43_RAW

.data
    V_user_num_77 SDWORD 0
    V_symbol_78 DWORD 0
    V_str_num_79 DWORD OFFSET EMPTY_STR
    V_user_name_80 SDWORD 0
    V_powerered_81 SDWORD 0
    V_r1_82 SDWORD 0
    V_r2_83 SDWORD 0
    V_r3_84 SDWORD 0
    V_r4_85 SDWORD 0
    V_test1_86 SDWORD 0
    V_test2_87 DWORD 0
    V_test3_88 DWORD OFFSET EMPTY_STR

.code

F_test_numbers_47 PROC
    LOCAL V_min_val_48:SDWORD
    LOCAL V_max_val_49:SDWORD
    LOCAL V_zero_val_50:SDWORD
    LOCAL V_hex_val_51:SDWORD
    LOCAL V_calc_52:SDWORD

    mov V_min_val_48, 0
    mov V_max_val_49, 0
    mov V_zero_val_50, 0
    mov V_hex_val_51, 0
    mov V_calc_52, 0

    mov eax, V_$L2_1
    movsx eax, ax
    mov V_min_val_48, eax
    mov eax, V_$L3_2
    movsx eax, ax
    mov V_max_val_49, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_zero_val_50, eax
    mov eax, V_$L5_4
    movsx eax, ax
    mov V_hex_val_51, eax
    mov eax, V_$L6_5
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_min_val_48
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_max_val_49
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_zero_val_50
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_hex_val_51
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
    mov V_calc_52, eax
    mov eax, V_calc_52
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_max_val_49
    push eax
    mov eax, V_$L3_2
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    jmp EXIT_F_test_numbers_47_1
EXIT_F_test_numbers_47_1:
    ret
F_test_numbers_47 ENDP

F_test_bitwise_53 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_a_54:SDWORD
    LOCAL V_b_55:SDWORD
    LOCAL V_res_and_56:SDWORD
    LOCAL V_res_or_57:SDWORD
    LOCAL V_res_not_58:SDWORD

    mov eax, P_ARG_0
    mov V_a_54, eax
    mov eax, P_ARG_1
    mov V_b_55, eax
    mov V_res_and_56, 0
    mov V_res_or_57, 0
    mov V_res_not_58, 0

    mov eax, V_a_54
    push eax
    mov eax, V_$L12_10
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_and_56, eax
    mov eax, V_b_55
    push eax
    mov eax, V_$L13_11
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_or_57, eax
    mov eax, V_a_54
    not ax
    movsx eax, ax
    movsx eax, ax
    mov V_res_not_58, eax
    mov eax, V_$L14_12
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_res_and_56
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_res_or_57
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_res_not_58
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_res_and_56
    push eax
    mov eax, V_res_or_57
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
    jmp EXIT_F_test_bitwise_53_2
EXIT_F_test_bitwise_53_2:
    ret
F_test_bitwise_53 ENDP

F_test_nested_while_59 PROC P_ARG_0:SDWORD
    LOCAL V_limit_60:SDWORD
    LOCAL V_i_61:SDWORD
    LOCAL V_j_62:SDWORD
    LOCAL V_total_63:SDWORD

    mov eax, P_ARG_0
    mov V_limit_60, eax
    mov V_i_61, 0
    mov V_j_62, 0
    mov V_total_63, 0

    mov eax, V_$L16_13
    movsx eax, ax
    mov V_i_61, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_total_63, eax
WHILE_START_4:
    mov eax, V_i_61
    push eax
    mov eax, V_limit_60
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
    mov V_j_62, eax
WHILE_START_8:
    mov eax, V_j_62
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
    mov eax, V_total_63
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_total_63, eax
    mov eax, V_j_62
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_j_62, eax
    jmp WHILE_START_8
WHILE_END_9:
    mov eax, V_i_61
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_i_61, eax
    jmp WHILE_START_4
WHILE_END_5:
    mov eax, V_total_63
    movsx eax, ax
    jmp EXIT_F_test_nested_while_59_3
EXIT_F_test_nested_while_59_3:
    ret
F_test_nested_while_59 ENDP

F_factorial_64 PROC P_ARG_0:SDWORD
    LOCAL V_n_65:SDWORD
    LOCAL V_res_66:SDWORD

    mov eax, P_ARG_0
    mov V_n_65, eax
    mov V_res_66, 0

    mov eax, V_$L20_15
    movsx eax, ax
    mov V_res_66, eax
WHILE_START_13:
    mov eax, V_n_65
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
    mov eax, V_n_65
    push eax
    mov eax, V_n_65
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_factorial_64
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_66, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_n_65, eax
    jmp WHILE_START_13
WHILE_END_14:
    mov eax, V_res_66
    movsx eax, ax
    jmp EXIT_F_factorial_64_12
EXIT_F_factorial_64_12:
    ret
F_factorial_64 ENDP

F_fib_67 PROC P_ARG_0:SDWORD
    LOCAL V_n_68:SDWORD
    LOCAL V_res_69:SDWORD

    mov eax, P_ARG_0
    mov V_n_68, eax
    mov V_res_69, 0

    mov eax, V_n_68
    movsx eax, ax
    mov V_res_69, eax
WHILE_START_18:
    mov eax, V_n_68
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
    mov eax, V_n_68
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_67
    push eax
    mov eax, V_n_68
    push eax
    mov eax, V_$L9_8
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_67
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_69, eax
    mov eax, V_$L4_3
    movsx eax, ax
    mov V_n_68, eax
    jmp WHILE_START_18
WHILE_END_19:
    mov eax, V_res_69
    movsx eax, ax
    jmp EXIT_F_fib_67_17
EXIT_F_fib_67_17:
    ret
F_fib_67 ENDP

F_test_fib_70 PROC
    LOCAL V_f6_71:SDWORD
    LOCAL V_f10_72:SDWORD

    mov V_f6_71, 0
    mov V_f10_72, 0

    mov eax, V_$L31_16
    push eax
    call F_fib_67
    movsx eax, ax
    mov V_f6_71, eax
    mov eax, V_$L8_7
    push eax
    call F_fib_67
    movsx eax, ax
    mov V_f10_72, eax
    mov eax, V_$L33_17
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_f6_71
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L34_18
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_f10_72
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L4_3
    movsx eax, ax
    jmp EXIT_F_test_fib_70_22
EXIT_F_test_fib_70_22:
    ret
F_test_fib_70 ENDP

F_test_loops_and_cmp_73 PROC
    LOCAL V_ok_count_74:SDWORD
    LOCAL V_outer_75:SDWORD
    LOCAL V_inner_76:SDWORD

    mov V_ok_count_74, 0
    mov V_outer_75, 0
    mov V_inner_76, 0

    mov eax, V_$L4_3
    movsx eax, ax
    mov V_ok_count_74, eax
    mov eax, V_$L37_19
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
WHILE_START_24:
    mov eax, V_$L38_20
    push eax
    mov eax, V_$L38_20
    mov ebx, eax
    pop eax
    cmp ax, bx
    je CMP_TRUE_26
    mov eax, 0
    jmp CMP_DONE_27
CMP_TRUE_26:
    mov eax, 1
CMP_DONE_27:
    cmp ax, 0
    je WHILE_END_25
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_25
    jmp WHILE_START_24
WHILE_END_25:
WHILE_START_28:
    mov eax, V_$L38_20
    push eax
    mov eax, V_$L42_21
    mov ebx, eax
    pop eax
    cmp ax, bx
    jne CMP_TRUE_30
    mov eax, 0
    jmp CMP_DONE_31
CMP_TRUE_30:
    mov eax, 1
CMP_DONE_31:
    cmp ax, 0
    je WHILE_END_29
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_29
    jmp WHILE_START_28
WHILE_END_29:
WHILE_START_32:
    mov eax, V_$L44_22
    push eax
    mov eax, V_$L4_3
    mov ebx, eax
    pop eax
    cmp ax, bx
    jl CMP_TRUE_34
    mov eax, 0
    jmp CMP_DONE_35
CMP_TRUE_34:
    mov eax, 1
CMP_DONE_35:
    cmp ax, 0
    je WHILE_END_33
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_33
    jmp WHILE_START_32
WHILE_END_33:
WHILE_START_36:
    mov eax, V_$L8_7
    push eax
    mov eax, V_$L7_6
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_38
    mov eax, 0
    jmp CMP_DONE_39
CMP_TRUE_38:
    mov eax, 1
CMP_DONE_39:
    cmp ax, 0
    je WHILE_END_37
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_37
    jmp WHILE_START_36
WHILE_END_37:
WHILE_START_40:
    mov eax, V_$L50_23
    push eax
    mov eax, V_$L50_23
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_42
    mov eax, 0
    jmp CMP_DONE_43
CMP_TRUE_42:
    mov eax, 1
CMP_DONE_43:
    cmp ax, 0
    je WHILE_END_41
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_41
    jmp WHILE_START_40
WHILE_END_41:
WHILE_START_44:
    mov eax, V_$L53_24
    push eax
    mov eax, V_$L54_25
    mov ebx, eax
    pop eax
    cmp ax, bx
    jge CMP_TRUE_46
    mov eax, 0
    jmp CMP_DONE_47
CMP_TRUE_46:
    mov eax, 1
CMP_DONE_47:
    cmp ax, 0
    je WHILE_END_45
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_45
    jmp WHILE_START_44
WHILE_END_45:
WHILE_START_48:
    mov eax, V_$L8_7
    push eax
    mov eax, V_$L38_20
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_50
    mov eax, 0
    jmp CMP_DONE_51
CMP_TRUE_50:
    mov eax, 1
CMP_DONE_51:
    cmp ax, 0
    je WHILE_END_49
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L58_26
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_49
    jmp WHILE_START_48
WHILE_END_49:
    mov eax, V_$L59_27
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_ok_count_74
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L60_28
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L20_15
    movsx eax, ax
    mov V_outer_75, eax
WHILE_START_52:
    mov eax, V_outer_75
    push eax
    mov eax, V_$L42_21
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_54
    mov eax, 0
    jmp CMP_DONE_55
CMP_TRUE_54:
    mov eax, 1
CMP_DONE_55:
    cmp ax, 0
    je WHILE_END_53
    mov eax, V_$L20_15
    movsx eax, ax
    mov V_inner_76, eax
WHILE_START_56:
    mov eax, V_inner_76
    push eax
    mov eax, V_$L54_25
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_58
    mov eax, 0
    jmp CMP_DONE_59
CMP_TRUE_58:
    mov eax, 1
CMP_DONE_59:
    cmp ax, 0
    je WHILE_END_57
WHILE_START_60:
    mov eax, V_inner_76
    push eax
    mov eax, V_$L9_8
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_62
    mov eax, 0
    jmp CMP_DONE_63
CMP_TRUE_62:
    mov eax, 1
CMP_DONE_63:
    cmp ax, 0
    je WHILE_END_61
    jmp WHILE_END_61
    jmp WHILE_START_60
WHILE_END_61:
WHILE_START_64:
    mov eax, V_inner_76
    push eax
    mov eax, V_$L42_21
    mov ebx, eax
    pop eax
    cmp ax, bx
    je CMP_TRUE_66
    mov eax, 0
    jmp CMP_DONE_67
CMP_TRUE_66:
    mov eax, 1
CMP_DONE_67:
    cmp ax, 0
    je WHILE_END_65
    jmp WHILE_END_65
    jmp WHILE_START_64
WHILE_END_65:
WHILE_START_68:
    mov eax, V_inner_76
    push eax
    mov eax, V_$L9_8
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_70
    mov eax, 0
    jmp CMP_DONE_71
CMP_TRUE_70:
    mov eax, 1
CMP_DONE_71:
    cmp ax, 0
    je WHILE_END_69
    mov eax, V_ok_count_74
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_ok_count_74, eax
    jmp WHILE_END_69
    jmp WHILE_START_68
WHILE_END_69:
    mov eax, V_inner_76
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_inner_76, eax
    jmp WHILE_START_56
WHILE_END_57:
    mov eax, V_outer_75
    push eax
    mov eax, V_$L20_15
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_outer_75, eax
    jmp WHILE_START_52
WHILE_END_53:
    mov eax, V_$L71_29
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_ok_count_74
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_ok_count_74
    movsx eax, ax
    jmp EXIT_F_test_loops_and_cmp_73_23
EXIT_F_test_loops_and_cmp_73_23:
    ret
F_test_loops_and_cmp_73 ENDP

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_$L72_30
    mov V_symbol_78, eax
    mov eax, V_$L73_31
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_symbol_78
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L74_32
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_user_name_80
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L38_20
    push eax
    mov eax, V_$L9_8
    push eax
    call power
    movsx eax, ax
    mov V_powerered_81, eax
    mov eax, V_$L77_33
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_powerered_81
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L78_34
    push eax
    call itos
    mov V_str_num_79, eax
    mov eax, V_$L79_35
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_str_num_79
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    call F_test_numbers_47
    movsx eax, ax
    mov V_r1_82, eax
    mov eax, V_$L38_20
    push eax
    mov eax, V_$L80_36
    push eax
    call F_test_bitwise_53
    movsx eax, ax
    mov V_r2_83, eax
    mov eax, V_$L20_15
    push eax
    call F_test_nested_while_59
    movsx eax, ax
    mov V_r3_84, eax
    mov eax, V_$L38_20
    push eax
    call F_factorial_64
    movsx eax, ax
    mov V_r4_85, eax
    call F_test_fib_70
    mov eax, V_$L84_37
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_r3_84
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L85_38
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_r4_85
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L86_39
    push eax
    call topolish
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L87_40
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L88_41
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
TRIM_LOOP_73:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_74
    cmp al, 13
    je zeroTRIM_LOOP_73
    cmp al, 10
    je zeroTRIM_LOOP_73
    inc edi
    jmp TRIM_LOOP_73
zeroTRIM_LOOP_73:
    mov BYTE PTR [edi], 0
TRIM_DONE_74:
    mov V_test1_86, 0
    lea eax, V_test1_86
    push eax
    push OFFSET fmt_in_s
    push esi
    call sscanf
    add esp, 12
    movsx eax, WORD PTR V_test1_86
    mov V_test1_86, eax
    mov eax, V_test1_86
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L89_42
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
TRIM_LOOP_75:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_76
    cmp al, 13
    je zeroTRIM_LOOP_75
    cmp al, 10
    je zeroTRIM_LOOP_75
    inc edi
    jmp TRIM_LOOP_75
zeroTRIM_LOOP_75:
    mov BYTE PTR [edi], 0
TRIM_DONE_76:
    movzx eax, BYTE PTR [esi]
    mov V_test2_87, eax
    mov eax, V_test2_87
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L90_43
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
TRIM_LOOP_77:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_78
    cmp al, 13
    je zeroTRIM_LOOP_77
    cmp al, 10
    je zeroTRIM_LOOP_77
    inc edi
    jmp TRIM_LOOP_77
zeroTRIM_LOOP_77:
    mov BYTE PTR [edi], 0
TRIM_DONE_78:
    mov V_test3_88, esi
    mov eax, V_test3_88
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    call F_test_loops_and_cmp_73
    mov eax, V_$L4_3
    movsx eax, ax
    jmp EXIT_main_72
EXIT_main_72:
    push 0
    call ExitProcess
main ENDP

RUNTIME_DIV_ZERO:
    push -1
    call ExitProcess

end main
