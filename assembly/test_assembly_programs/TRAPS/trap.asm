.ORIG x3000
        ; test PUTS
        LEA R0, MSG
        PUTS

        ; test OUT (print 'A')
        AND R0, R0, #0
        ; ADD R0, R0, #65     ; R0 = 'A' (wont work, 65 > 15)
        LD R0, CHAR_A       ; load 'A' properly
        OUT

        ; test GETC + echo back with OUT
        GETC                ; R0 = typed char
        OUT                 ; echo it

        HALT

MSG     .STRINGZ "Type a char: \n"
CHAR_A  .FILL x0041
.END
