.ORIG x3000
Main     
	LD R3, F1
NEXT_FIB
    ADD R1, R3, #0
	JSR PRINT_NUMBER   ; Call number printing subroutine
    LD R0, NL
	OUT

	LD R2, F1
	LD R3, F0
	ADD R3, R3, R2
	ST R3, F1
	ST R2, F0

	LD R0, N
	ADD R0, R0, #-1
	ST R0, N
	BRp NEXT_FIB
	
	HALT


N 	.FILL #22
F0 	.FILL #0
F1 	.FILL #1
NL 	.FILL #10	; \n


; Number printing subroutine
; Inputs: R1 = number to print
; Destroys: R0-R7
PRINT_NUMBER
    ; Check if number is negative
    ADD R2, R1, #0     ; Copy number to R2
    BRzp POSITIVE      ; Skip negative handling if positive

    ; Handle negative numbers
    LD R0, MINUS_SIGN  ; Print minus sign
    OUT
    NOT R1, R1         ; Negate the number
    ADD R1, R1, #1

POSITIVE
    ; Initialize stack pointer
    LD R4, STACK_TOP   ; R4 = stack pointer

    ; Convert to digits and push to stack
DIGIT_LOOP
    ; Divide by 10 using repeated subtraction
    AND R5, R5, #0     ; R5 will be quotient
DIVIDE_LOOP
    ADD R1, R1, #-10   ; Subtract 10
    BRn DONE_DIVIDE    ; If negative, we're done
    ADD R5, R5, #1     ; Increment quotient
    BR DIVIDE_LOOP

DONE_DIVIDE
    ADD R1, R1, #10    ; Restore remainder (0-9)
    LD R6, ASCII_ZERO  ; Load ASCII conversion value
    ADD R0, R1, R6     ; Convert digit to ASCII
    STR R0, R4, #0     ; Push ASCII digit to stack
    ADD R4, R4, #-1    ; Decrement stack pointer
    
    ; Prepare quotient for next iteration
    ADD R1, R5, #0     ; Move quotient to R1
    BRnp DIGIT_LOOP    ; Continue if quotient not zero

    ; Pop and print digits from stack
PRINT_LOOP
    ADD R4, R4, #1     ; Increment stack pointer
    LDR R0, R4, #0     ; Load digit
    OUT                ; Print digit
    LD R5, STACK_TOP   ; Check if we've reached stack top
    NOT R5, R5
    ADD R5, R5, #1
    ADD R5, R5, R4
    BRnz PRINT_LOOP    ; Continue until stack is empty

    RET

; Constants and Storage
MINUS_SIGN  .FILL x2D   ; ASCII for '-'
STACK_TOP   .FILL x3FFF ; Top of stack in LC3 memory
ASCII_ZERO  .FILL #48   ; ASCII value for '0'

.END