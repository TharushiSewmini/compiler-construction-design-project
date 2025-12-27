; Generated Assembly Code
; Compiler: MyCompiler
; Target: Generic RISC Architecture

.data
    Calculator      .word 0        ; Variable declaration
    value           .word 0        ; Variable declaration
    setValue        .word 0        ; Variable declaration
    v               .word 0        ; Variable declaration
    getValue        .word 0        ; Variable declaration

.text
.globl main

main:
    ; Program entry point
    ; Stack frame setup
    ADDI SP, SP, -4
    STW  RA, 0(SP)

    ; Variable initialization and operations
    ; Example: x := 10
    LDI  R1, 10         ; Load immediate value 10
    STW  R1, x          ; Store to variable x

    ; Example: write(x)
    LDW  R1, x          ; Load variable x
    CALL _write         ; Call write function

    ; Program exit
    LDW  RA, 0(SP)
    ADDI SP, SP, 4
    RET

; Runtime library functions
_write:
    ; Write integer to output
    ; Input: R1 contains value to write
    SYSCALL 1
    RET

_read:
    ; Read integer from input
    ; Output: R1 contains read value
    SYSCALL 2
    RET

; End of generated code
