.ORIG x3000
        AND R0, R0, #0
        ADD R0, R0, #5      ; R0 = 5
        STI R0, PTR         ; memory[memory[PC + offset to PTR]] = 5
        AND R1, R1, #0
        LDI R1, PTR         ; R1 = memory[memory[PC + offset to PTR]]
        ADD R2, R1, #-5     ; R2 = 0 if correct
        BRz PASS
        LEA R0, FAIL_MSG
        PUTS
        BRnzp DONE
PASS    LEA R0, PASS_MSG
        PUTS
DONE    HALT

PTR         .FILL STORAGE   ; assembler fills in STORAGE's actual address
STORAGE     .FILL x0000
PASS_MSG    .STRINGZ "LDI/STI OK\n"
FAIL_MSG    .STRINGZ "LDI/STI FAIL\n"
.END
