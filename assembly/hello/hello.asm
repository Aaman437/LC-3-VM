.ORIG x3000

LEA R0, HELLO      ; load address of HELLO string into R0
PUTS               ; trap routine that prints a string from R0

HALT               ; stop execution

HELLO .STRINGZ "Hello, World!"

.END
