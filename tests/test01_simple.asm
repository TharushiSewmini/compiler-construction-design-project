; Generated Assembly Code
; Compiler: MyCompiler with Register Allocation

.data
    z               .word 0

.text
.globl main

main:
    PUSH RA
    PUSH FP
    MOV  FP, SP
    ADDI SP, SP, -16

    LDI  R2, 10
    STW  R2, z

    MOV  SP, FP
    POP  FP
    POP  RA
    LDI  R1, 0
    RET

_write:
    SYSCALL 1
    RET

_read:
    SYSCALL 2
    RET

