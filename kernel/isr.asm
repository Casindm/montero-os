bits 32

section .text

global isr0
global isr13

extern exception_handler

; #DE: vector 0, no tiene error code
isr0:
    cli
    ; #DE no tiene código de error.
    push dword 0
    ; Número de vector: división por cero = 0.
    push dword 0
    jmp exception_common


; #GP: vector 13, la CPU ya empujó error code
isr13:
    cli
    push dword 13       ; vector
    jmp exception_common

exception_common:
    ; Guardar registros generales.
    pushad

    ; Pasar a C un puntero al contexto.
    push esp
    call exception_handler
    add esp, 4

    ; Restaurar registros.
    popad
    ; Eliminar vector y código de error.
    add esp, 8

    ; Restaurar EIP, CS y EFLAGS.
    iret