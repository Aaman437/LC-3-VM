.ORIG x3000

        ;---------------------------------------------------------
        ; Step 1: Initialize Pointers
        ;---------------------------------------------------------
        LEA R1, STRING      ; R1 = Left pointer (start of string)
        LEA R2, STRING      ; R2 = Right pointer (will find the end)

        ;---------------------------------------------------------
        ; Step 2: Move Right Pointer to the Last Character
        ;---------------------------------------------------------
FIND_END
        LDR R3, R2, #0      ; Load char at Right pointer
        BRz FOUL_EMPTY      ; If string is empty initially, handle it
        
        LDR R3, R2, #1      ; Look ahead to the next character
        BRz START_COMPARE   ; If next char is '\0', R2 is at the last character
        ADD R2, R2, #1      ; Move Right pointer forward
        BRnzp FIND_END

        ;---------------------------------------------------------
        ; Step 3: Compare Characters Inward
        ;---------------------------------------------------------
START_COMPARE
        ; Check if pointers have crossed or met
        NOT R3, R2          ; Two-pointer loop condition: while (Left < Right)
        ADD R3, R3, #1      ; R3 = -Right
        ADD R3, R1, R3      ; R3 = Left - Right
        BRzp IS_PALINDROME  ; If Left >= Right, all checks passed!

        ; Load and compare characters
        LDR R4, R1, #0      ; R4 = *Left
        LDR R5, R2, #0      ; R5 = *Right
        
        NOT R5, R5          ; Negate R5 to subtract
        ADD R5, R5, #1      ; R5 = -*Right
        ADD R5, R4, R5      ; R5 = *Left - *Right
        BRnp NOT_PALINDROME ; If non-zero, characters mismatch -> Not a palindrome

        ; Move pointers inward
        ADD R1, R1, #1      ; Left++
        ADD R2, R2, #-1     ; Right--
        BRnzp START_COMPARE

        ;---------------------------------------------------------
        ; Step 4: Output Results
        ;---------------------------------------------------------
IS_PALINDROME
        LEA R0, PAL_MSG
        PUTS
        BRnzp DONE

NOT_PALINDROME
        LEA R0, NOT_MSG
        PUTS
        BRnzp DONE

FOUL_EMPTY
        LEA R0, EMPTY_MSG   ; Handle case where string is completely empty
        PUTS

DONE
        HALT

        ;---------------------------------------------------------
        ; Data Block
        ;---------------------------------------------------------
STRING    .STRINGZ "racecar"       ; Change this to test different strings
PAL_MSG   .STRINGZ "The string is a palindrome.\n"
NOT_MSG   .STRINGZ "The string is NOT a palindrome.\n"
EMPTY_MSG .STRINGZ "The string is empty.\n"

        .END
