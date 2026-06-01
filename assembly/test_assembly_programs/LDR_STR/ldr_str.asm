.ORIG x3000
        LEA R1, STORAGE     ; R1 = base address
        AND R0, R0, #0
        ADD R0, R0, #9      ; R0 = 9
        STR R0, R1, #0      ; memory[R1 + 0] = 9
        STR R0, R1, #1      ; memory[R1 + 1] = 9
        AND R2, R2, #0
        LDR R2, R1, #0      ; R2 = memory[R1 + 0]
        LDR R3, R1, #1      ; R3 = memory[R1 + 1]
        ADD R4, R2, #-9     ; R4 = 0 if correct
        BRnp FAIL
        ADD R4, R3, #-9
        BRnp FAIL
        LEA R0, PASS_MSG
        PUTS
        BRnzp DONE
FAIL    LEA R0, FAIL_MSG
        PUTS
DONE    HALT

STORAGE     .BLKW 2
PASS_MSG    .STRINGZ "LDR/STR OK\n"
FAIL_MSG    .STRINGZ "LDR/STR FAIL\n"
.END
