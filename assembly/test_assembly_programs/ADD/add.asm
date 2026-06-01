.ORIG x3000
        AND R0, R0, #0      ; R0 = 0
        ADD R0, R0, #10     ; R0 = 10  (immediate mode)
        AND R1, R1, #0      ; R1 = 0
        ADD R1, R1, #5      ; R1 = 5
        ADD R2, R0, R1      ; R2 = 15  (register mode)

        LD R3, ASCII_ZERO
        ADD R0, R2, R3      ; R0 = '0' + 15? won't work past 9
        ; just test R2 = 15 via branch
        ADD R4, R2, #-15    ; R4 = 0 if ADD is correct
        BRz PASS
        LEA R0, FAIL_MSG
        PUTS
        BRnzp DONE
PASS    LEA R0, PASS_MSG
        PUTS
DONE    HALT

ASCII_ZERO  .FILL x0030
PASS_MSG    .STRINGZ "ADD OK\n"
FAIL_MSG    .STRINGZ "ADD FAIL\n"
.END
