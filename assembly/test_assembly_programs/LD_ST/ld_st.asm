.ORIG x3000
        AND R0, R0, #0
        ADD R0, R0, #7      ; R0 = 7
        ST R0, STORAGE      ; store 7 into STORAGE
        AND R0, R0, #0      ; clear R0
        LD R0, STORAGE      ; reload it
        ADD R1, R0, #-7     ; R1 = 0 if LD/ST correct
        BRz PASS
        LEA R0, FAIL_MSG
        PUTS
        BRnzp DONE
PASS    LEA R0, PASS_MSG
        PUTS
		HALT
DONE    HALT

STORAGE     .FILL x0000
PASS_MSG    .STRINGZ "LD/ST OK\n"
FAIL_MSG    .STRINGZ "LD/ST FAIL\n"
.END
