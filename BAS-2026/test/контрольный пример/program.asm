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
    V_$L2_1 SDWORD 1
    V_$L4_2 SDWORD 2
    V_$L5_3 SDWORD 0
    V_$L9_4 SDWORD 5
    V_$L10_5 SDWORD 3
    V_$L12_6 SDWORD 16
    V_$L21_7 SDWORD -5
    V_$L23_8 SDWORD 10
    V_$L25_9 SDWORD -32768
    V_$L26_10 SDWORD -26
    V_$L27_11 DWORD 65
    V_$L28_12_RAW BYTE 207, 240, 238, 226, 229, 240, 234, 224, 32, 234, 232, 240, 232, 235, 235, 232
        BYTE 246, 251, 44, 32, 242, 224, 225, 243, 235, 255, 246, 232, 232, 58, 9, 91
        BYTE 79, 75, 93, 10, 207, 229, 240, 229, 237, 238, 241, 32, 241, 242, 240, 238
        BYTE 234, 232, 32, 226, 251, 239, 238, 235, 237, 229, 237, 33, 0
    V_$L28_12 DWORD OFFSET V_$L28_12_RAW
    V_$L29_13_RAW BYTE 61, 61, 61, 32, 49, 46, 32, 210, 229, 241, 242, 32, 242, 232, 239, 238
        BYTE 226, 32, 228, 224, 237, 237, 251, 245, 32, 232, 32, 235, 232, 242, 229, 240
        BYTE 224, 235, 238, 226, 32, 61, 61, 61, 0
    V_$L29_13 DWORD OFFSET V_$L29_13_RAW
    V_$L30_14_RAW BYTE 209, 232, 236, 226, 238, 235, 252, 237, 224, 255, 32, 238, 246, 229, 237, 234
        BYTE 224, 58, 32, 0
    V_$L30_14 DWORD OFFSET V_$L30_14_RAW
    V_$L31_15_RAW BYTE 204, 232, 237, 232, 236, 224, 235, 252, 237, 251, 233, 32, 115, 104, 111, 114
        BYTE 116, 32, 40, 45, 51, 50, 55, 54, 56, 41, 58, 32, 0
    V_$L31_15 DWORD OFFSET V_$L31_15_RAW
    V_$L32_16_RAW BYTE 216, 229, 241, 242, 237, 224, 228, 246, 224, 242, 229, 240, 232, 247, 237, 251
        BYTE 233, 32, 235, 232, 242, 229, 240, 224, 235, 32, 40, 45, 48, 120, 48, 48
        BYTE 49, 65, 32, 61, 32, 45, 50, 54, 41, 58, 32, 0
    V_$L32_16 DWORD OFFSET V_$L32_16_RAW
    V_$L34_17 SDWORD 15
    V_$L35_18 SDWORD 4
    V_$L37_19 SDWORD 254
    V_$L39_20 SDWORD 8
    V_$L40_21_RAW BYTE 61, 61, 61, 32, 50, 46, 32, 208, 229, 231, 243, 235, 252, 242, 224, 242
        BYTE 32, 241, 235, 238, 230, 237, 238, 227, 238, 32, 226, 251, 240, 224, 230, 229
        BYTE 237, 232, 255, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 51
        BYTE 49, 41, 32, 61, 61, 61, 0
    V_$L40_21 DWORD OFFSET V_$L40_21_RAW
    V_$L42_22 SDWORD 6
    V_$L43_23_RAW BYTE 40, 97, 32, 43, 32, 98, 41, 32, 42, 32, 40, 99, 32, 45, 32, 50
        BYTE 41, 32, 47, 32, 126, 100, 0
    V_$L43_23 DWORD OFFSET V_$L43_23_RAW
    V_$L44_24_RAW BYTE 61, 61, 61, 32, 51, 46, 32, 209, 242, 224, 237, 228, 224, 240, 242, 237
        BYTE 224, 255, 32, 225, 232, 225, 235, 232, 238, 242, 229, 234, 224, 32, 40, 112
        BYTE 111, 119, 101, 114, 44, 32, 105, 116, 111, 115, 44, 32, 116, 111, 112, 111
        BYTE 108, 105, 115, 104, 41, 32, 61, 61, 61, 0
    V_$L44_24 DWORD OFFSET V_$L44_24_RAW
    V_$L45_25_RAW BYTE 50, 32, 226, 32, 241, 242, 229, 239, 229, 237, 232, 32, 54, 32, 40, 241
        BYTE 242, 240, 238, 234, 238, 233, 32, 247, 229, 240, 229, 231, 32, 105, 116, 111
        BYTE 115, 41, 58, 32, 0
    V_$L45_25 DWORD OFFSET V_$L45_25_RAW
    V_$L46_26_RAW BYTE 206, 225, 240, 224, 242, 237, 224, 255, 32, 239, 238, 235, 252, 241, 234, 224
        BYTE 255, 32, 231, 224, 239, 232, 241, 252, 58, 32, 0
    V_$L46_26 DWORD OFFSET V_$L46_26_RAW
    V_$L47_27 SDWORD 7
    V_$L52_28_RAW BYTE 61, 61, 61, 32, 52, 46, 32, 208, 229, 234, 243, 240, 241, 232, 255, 44
        BYTE 32, 241, 240, 224, 226, 237, 229, 237, 232, 255, 32, 232, 32, 226, 235, 238
        BYTE 230, 229, 237, 237, 251, 229, 32, 246, 232, 234, 235, 251, 32, 61, 61, 61, 0
    V_$L52_28 DWORD OFFSET V_$L52_28_RAW
    V_$L53_29_RAW BYTE 102, 105, 98, 40, 55, 41, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241
        BYTE 255, 32, 49, 51, 41, 58, 32, 0
    V_$L53_29 DWORD OFFSET V_$L53_29_RAW
    V_$L54_30_RAW BYTE 207, 240, 238, 233, 228, 229, 237, 238, 32, 241, 240, 224, 226, 237, 229, 237
        BYTE 232, 233, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 54, 41
        BYTE 58, 32, 0
    V_$L54_30 DWORD OFFSET V_$L54_30_RAW
    V_$L55_31_RAW BYTE 202, 238, 237, 242, 240, 238, 235, 252, 237, 224, 255, 32, 241, 243, 236, 236
        BYTE 224, 32, 226, 235, 238, 230, 229, 237, 237, 251, 245, 32, 246, 232, 234, 235
        BYTE 238, 226, 32, 40, 238, 230, 232, 228, 224, 229, 242, 241, 255, 32, 51, 51
        BYTE 51, 41, 58, 32, 0
    V_$L55_31 DWORD OFFSET V_$L55_31_RAW
    V_$L56_32_RAW BYTE 61, 61, 61, 32, 53, 46, 32, 210, 229, 241, 242, 32, 226, 226, 238, 228
        BYTE 224, 32, 40, 115, 104, 111, 114, 116, 44, 32, 99, 104, 97, 114, 44, 32
        BYTE 115, 116, 114, 105, 110, 103, 41, 32, 61, 61, 61, 0
    V_$L56_32 DWORD OFFSET V_$L56_32_RAW
    V_$L57_33_RAW BYTE 194, 226, 229, 228, 232, 242, 229, 32, 246, 229, 235, 238, 229, 32, 247, 232
        BYTE 241, 235, 238, 32, 40, 115, 104, 111, 114, 116, 41, 58, 32, 0
    V_$L57_33 DWORD OFFSET V_$L57_33_RAW
    V_$L58_34_RAW BYTE 215, 232, 241, 235, 238, 32, 43, 32, 49, 48, 32, 61, 32, 0
    V_$L58_34 DWORD OFFSET V_$L58_34_RAW
    V_$L60_35_RAW BYTE 194, 226, 229, 228, 232, 242, 229, 32, 238, 228, 232, 237, 32, 241, 232, 236
        BYTE 226, 238, 235, 32, 40, 99, 104, 97, 114, 41, 58, 32, 0
    V_$L60_35 DWORD OFFSET V_$L60_35_RAW
    V_$L61_36_RAW BYTE 209, 232, 236, 226, 238, 235, 58, 32, 0
    V_$L61_36 DWORD OFFSET V_$L61_36_RAW
    V_$L62_37_RAW BYTE 194, 226, 229, 228, 232, 242, 229, 32, 241, 242, 240, 238, 234, 243, 32, 241
        BYTE 32, 239, 240, 238, 225, 229, 235, 224, 236, 232, 32, 40, 115, 116, 114, 105
        BYTE 110, 103, 41, 58, 32, 0
    V_$L62_37 DWORD OFFSET V_$L62_37_RAW
    V_$L63_38_RAW BYTE 209, 242, 240, 238, 234, 224, 58, 32, 0
    V_$L63_38 DWORD OFFSET V_$L63_38_RAW

.data
    V_dec_min_56 SDWORD 0
    V_hex_val_57 SDWORD 0
    V_expr_res_58 SDWORD 0
    V_fib_val_59 SDWORD 0
    V_pow_val_60 SDWORD 0
    V_cmp_ok_61 SDWORD 0
    V_chk_sum_62 SDWORD 0
    V_user_num_63 SDWORD 0
    V_grade_64 DWORD 0
    V_user_char_65 DWORD 0
    V_text_info_66 DWORD OFFSET EMPTY_STR
    V_num_as_str_67 DWORD OFFSET EMPTY_STR
    V_polish_res_68 DWORD OFFSET EMPTY_STR
    V_user_str_69 DWORD OFFSET EMPTY_STR

.code

F_fib_42 PROC P_ARG_0:SDWORD
    LOCAL V_n_43:SDWORD
    LOCAL V_res_44:SDWORD

    mov eax, P_ARG_0
    mov V_n_43, eax
    mov V_res_44, 0

    mov eax, V_n_43
    movsx eax, ax
    mov V_res_44, eax
WHILE_START_2:
    mov eax, V_n_43
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_4
    mov eax, 0
    jmp CMP_DONE_5
CMP_TRUE_4:
    mov eax, 1
CMP_DONE_5:
    cmp ax, 0
    je WHILE_END_3
    mov eax, V_n_43
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_42
    push eax
    mov eax, V_n_43
    push eax
    mov eax, V_$L4_2
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    push eax
    call F_fib_42
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_res_44, eax
    mov eax, V_$L5_3
    movsx eax, ax
    mov V_n_43, eax
    jmp WHILE_START_2
WHILE_END_3:
    mov eax, V_res_44
    movsx eax, ax
    jmp EXIT_F_fib_42_1
EXIT_F_fib_42_1:
    ret
F_fib_42 ENDP

F_calc_checksum_45 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_limit_46:SDWORD
    LOCAL V_mask_47:SDWORD
    LOCAL V_outer_48:SDWORD
    LOCAL V_inner_49:SDWORD
    LOCAL V_acc_50:SDWORD
    LOCAL V_filtered_51:SDWORD

    mov eax, P_ARG_0
    mov V_limit_46, eax
    mov eax, P_ARG_1
    mov V_mask_47, eax
    mov V_outer_48, 0
    mov V_inner_49, 0
    mov V_acc_50, 0
    mov V_filtered_51, 0

    mov eax, V_$L2_1
    movsx eax, ax
    mov V_outer_48, eax
    mov eax, V_$L5_3
    movsx eax, ax
    mov V_acc_50, eax
WHILE_START_7:
    mov eax, V_outer_48
    push eax
    mov eax, V_limit_46
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_9
    mov eax, 0
    jmp CMP_DONE_10
CMP_TRUE_9:
    mov eax, 1
CMP_DONE_10:
    cmp ax, 0
    je WHILE_END_8
    mov eax, V_$L2_1
    movsx eax, ax
    mov V_inner_49, eax
WHILE_START_11:
    mov eax, V_inner_49
    push eax
    mov eax, V_$L9_4
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_13
    mov eax, 0
    jmp CMP_DONE_14
CMP_TRUE_13:
    mov eax, 1
CMP_DONE_14:
    cmp ax, 0
    je WHILE_END_12
WHILE_START_15:
    mov eax, V_inner_49
    push eax
    mov eax, V_$L10_5
    mov ebx, eax
    pop eax
    cmp ax, bx
    jg CMP_TRUE_17
    mov eax, 0
    jmp CMP_DONE_18
CMP_TRUE_17:
    mov eax, 1
CMP_DONE_18:
    cmp ax, 0
    je WHILE_END_16
    jmp WHILE_END_16
    jmp WHILE_START_15
WHILE_END_16:
WHILE_START_19:
    mov eax, V_inner_49
    push eax
    mov eax, V_$L10_5
    mov ebx, eax
    pop eax
    cmp ax, bx
    jle CMP_TRUE_21
    mov eax, 0
    jmp CMP_DONE_22
CMP_TRUE_21:
    mov eax, 1
CMP_DONE_22:
    cmp ax, 0
    je WHILE_END_20
    mov eax, V_outer_48
    push eax
    mov eax, V_$L12_6
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    push eax
    mov eax, V_inner_49
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    push eax
    mov eax, V_mask_47
    not ax
    movsx eax, ax
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_filtered_51, eax
    mov eax, V_acc_50
    push eax
    mov eax, V_filtered_51
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_acc_50, eax
    jmp WHILE_END_20
    jmp WHILE_START_19
WHILE_END_20:
    mov eax, V_inner_49
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_inner_49, eax
    jmp WHILE_START_11
WHILE_END_12:
    mov eax, V_outer_48
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_outer_48, eax
    jmp WHILE_START_7
WHILE_END_8:
    mov eax, V_acc_50
    movsx eax, ax
    jmp EXIT_F_calc_checksum_45_6
EXIT_F_calc_checksum_45_6:
    ret
F_calc_checksum_45 ENDP

F_check_comparisons_52 PROC P_ARG_0:SDWORD, P_ARG_1:SDWORD
    LOCAL V_a_53:SDWORD
    LOCAL V_b_54:SDWORD
    LOCAL V_passed_55:SDWORD

    mov eax, P_ARG_0
    mov V_a_53, eax
    mov eax, P_ARG_1
    mov V_b_54, eax
    mov V_passed_55, 0

    mov eax, V_$L5_3
    movsx eax, ax
    mov V_passed_55, eax
WHILE_START_24:
    mov eax, V_a_53
    push eax
    mov eax, V_a_53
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
    mov eax, V_passed_55
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_passed_55, eax
    jmp WHILE_END_25
    jmp WHILE_START_24
WHILE_END_25:
WHILE_START_28:
    mov eax, V_a_53
    push eax
    mov eax, V_b_54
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
    mov eax, V_passed_55
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_passed_55, eax
    jmp WHILE_END_29
    jmp WHILE_START_28
WHILE_END_29:
WHILE_START_32:
    mov eax, V_b_54
    push eax
    mov eax, V_a_53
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
    mov eax, V_passed_55
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_passed_55, eax
    jmp WHILE_END_33
    jmp WHILE_START_32
WHILE_END_33:
WHILE_START_36:
    mov eax, V_a_53
    push eax
    mov eax, V_b_54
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
    mov eax, V_passed_55
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_passed_55, eax
    jmp WHILE_END_37
    jmp WHILE_START_36
WHILE_END_37:
WHILE_START_40:
    mov eax, V_b_54
    push eax
    mov eax, V_$L21_7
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
    mov eax, V_passed_55
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_passed_55, eax
    jmp WHILE_END_41
    jmp WHILE_START_40
WHILE_END_41:
WHILE_START_44:
    mov eax, V_a_53
    push eax
    mov eax, V_$L23_8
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
    mov eax, V_passed_55
    push eax
    mov eax, V_$L2_1
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_passed_55, eax
    jmp WHILE_END_45
    jmp WHILE_START_44
WHILE_END_45:
    mov eax, V_passed_55
    movsx eax, ax
    jmp EXIT_F_check_comparisons_52_23
EXIT_F_check_comparisons_52_23:
    ret
F_check_comparisons_52 ENDP

main PROC
    push 1251
    call SetConsoleCP
    push 1251
    call SetConsoleOutputCP

    mov eax, V_$L25_9
    movsx eax, ax
    mov V_dec_min_56, eax
    mov eax, V_$L26_10
    movsx eax, ax
    mov V_hex_val_57, eax
    mov eax, V_$L27_11
    mov V_grade_64, eax
    mov eax, V_$L28_12
    mov V_text_info_66, eax
    mov eax, V_$L29_13
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_text_info_66
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L30_14
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_grade_64
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L31_15
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_dec_min_56
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L32_16
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_hex_val_57
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L21_7
    push eax
    mov eax, V_$L34_17
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    push eax
    mov eax, V_$L35_18
    push eax
    mov eax, V_$L4_2
    mov ebx, eax
    pop eax
    sub ax, bx
    movsx eax, ax
    mov ebx, eax
    pop eax
    imul bx
    movsx eax, ax
    push eax
    mov eax, V_$L37_19
    not ax
    movsx eax, ax
    push eax
    mov eax, V_$L10_5
    mov ebx, eax
    pop eax
    and ax, bx
    movsx eax, ax
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    push eax
    mov eax, V_$L39_20
    mov ebx, eax
    pop eax
    or ax, bx
    movsx eax, ax
    movsx eax, ax
    mov V_expr_res_58, eax
    mov eax, V_$L40_21
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_expr_res_58
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L42_22
    push eax
    mov eax, V_$L4_2
    push eax
    call power
    movsx eax, ax
    mov V_pow_val_60, eax
    mov eax, V_pow_val_60
    push eax
    call itos
    mov V_num_as_str_67, eax
    mov eax, V_$L43_23
    push eax
    call topolish
    mov V_polish_res_68, eax
    mov eax, V_$L44_24
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L45_25
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_num_as_str_67
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L46_26
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_polish_res_68
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L47_27
    push eax
    call F_fib_42
    movsx eax, ax
    mov V_fib_val_59, eax
    mov eax, V_$L21_7
    push eax
    mov eax, V_$L23_8
    push eax
    call F_check_comparisons_52
    movsx eax, ax
    mov V_cmp_ok_61, eax
    mov eax, V_$L4_2
    push eax
    mov eax, V_$L10_5
    push eax
    call F_calc_checksum_45
    movsx eax, ax
    mov V_chk_sum_62, eax
    mov eax, V_$L52_28
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L53_29
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_fib_val_59
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L54_30
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_cmp_ok_61
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L55_31
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_chk_sum_62
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L56_32
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L57_33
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
TRIM_LOOP_49:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_50
    cmp al, 13
    je zeroTRIM_LOOP_49
    cmp al, 10
    je zeroTRIM_LOOP_49
    inc edi
    jmp TRIM_LOOP_49
zeroTRIM_LOOP_49:
    mov BYTE PTR [edi], 0
TRIM_DONE_50:
    mov V_user_num_63, 0
    lea eax, V_user_num_63
    push eax
    push OFFSET fmt_in_s
    push esi
    call sscanf
    add esp, 12
    movsx eax, WORD PTR V_user_num_63
    mov V_user_num_63, eax
    mov eax, V_$L58_34
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_user_num_63
    push eax
    mov eax, V_$L23_8
    mov ebx, eax
    pop eax
    add ax, bx
    movsx eax, ax
    push eax
    push OFFSET fmt_out_s
    call printf
    add esp, 8
    mov eax, V_$L60_35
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
TRIM_LOOP_51:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_52
    cmp al, 13
    je zeroTRIM_LOOP_51
    cmp al, 10
    je zeroTRIM_LOOP_51
    inc edi
    jmp TRIM_LOOP_51
zeroTRIM_LOOP_51:
    mov BYTE PTR [edi], 0
TRIM_DONE_52:
    movzx eax, BYTE PTR [esi]
    mov V_user_char_65, eax
    mov eax, V_$L61_36
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_user_char_65
    push eax
    push OFFSET fmt_out_c
    call printf
    add esp, 8
    mov eax, V_$L62_37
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
TRIM_LOOP_53:
    mov al, [edi]
    test al, al
    jz TRIM_DONE_54
    cmp al, 13
    je zeroTRIM_LOOP_53
    cmp al, 10
    je zeroTRIM_LOOP_53
    inc edi
    jmp TRIM_LOOP_53
zeroTRIM_LOOP_53:
    mov BYTE PTR [edi], 0
TRIM_DONE_54:
    mov V_user_str_69, esi
    mov eax, V_$L63_38
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_user_str_69
    push eax
    push OFFSET fmt_out_t
    call printf
    add esp, 8
    mov eax, V_$L5_3
    movsx eax, ax
    jmp EXIT_main_48
EXIT_main_48:
    push 0
    call ExitProcess
main ENDP

RUNTIME_DIV_ZERO:
    push -1
    call ExitProcess

end main
