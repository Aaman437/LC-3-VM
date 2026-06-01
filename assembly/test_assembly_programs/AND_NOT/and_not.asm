.ORIG x3000
        AND R0, R0, #0      ; R0 = 0
        ADD R0, R0, #15     ; R0 = 0x000F
        NOT R1, R0          ; R1 = 0xFFF0
        AND R2, R0, R1      ; R2 = 0x000F & 0xFFF0 = 0x0000
        BRz PASS
        LEA R0, FAIL_MSG
        PUTS
        BRnzp DONE
PASS    LEA R0, PASS_MSG
        PUTS
DONE    HALT

PASS_MSG    .STRINGZ "AND/NOT OK\n"
FAIL_MSG    .STRINGZ "AND/NOT FAIL\n"
.END
