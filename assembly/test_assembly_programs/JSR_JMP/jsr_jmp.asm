.ORIG x3000
        AND R0, R0, #0      ; R0 = return flag
        JSR SUBROUTINE      ; call, R7 = return address
        ADD R1, R0, #-1     ; R1 = 0 if subroutine set R0 = 1
        BRz PASS
        LEA R0, FAIL_MSG
        PUTS
        BRnzp DONE
PASS    LEA R0, PASS_MSG
        PUTS
        BRnzp DONE

SUBROUTINE
        ADD R0, R0, #1      ; set R0 = 1 as proof of execution
        JMP R7              ; return

DONE    HALT

PASS_MSG    .STRINGZ "JSR/JMP OK\n"
FAIL_MSG    .STRINGZ "JSR/JMP FAIL\n"
.END
