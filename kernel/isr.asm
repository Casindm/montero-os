bits 32

section .text

extern exception_handler

%macro ISR_NOERR 1
global isr%1

isr%1:
    cli
    ; Código de error = 0.
    push dword 0
    ; Número de vector.
    push dword %1
    jmp exception_common
%endmacro


%macro ISR_ERR 1
global isr%1

isr%1:
    cli
    ; Número de vector.
    push dword %1
    jmp exception_common
%endmacro


ISR_NOERR 0     ; #DE — Divide Error
ISR_NOERR 1     ; #DB — Debug
ISR_NOERR 2     ; 
ISR_NOERR 3     ; #BP — Breakpoint
ISR_NOERR 4     ; 
ISR_NOERR 5     ; 
ISR_NOERR 6     ; #UD — Invalid Opcode
ISR_NOERR 7     ; 

ISR_ERR   8     ; #DF — Double Fault
ISR_NOERR 9     ; 

ISR_ERR   10    ; TS — Invalid TSS
ISR_ERR   11    ; #NP — Segment Not Present
ISR_ERR   12    ; #SS — Stack-Segment Fault
ISR_ERR   13    ; #GP — General Protection Fault
ISR_ERR   14    ; #PF — Page Fault

ISR_NOERR 15    ; 
ISR_NOERR 16    ; #MF — x87 Floating-Point Exception
ISR_ERR   17    ; #AC — Alignment Check

ISR_NOERR 18    ; #MC — Machine Check
ISR_NOERR 19    ; #XM — SIMD Floating-Point Exception
ISR_NOERR 20    ; #VE — Virtualization Exception
ISR_ERR   21    ; #CP — Control Protection Exception

ISR_NOERR 22    ; 
ISR_NOERR 23    ; 
ISR_NOERR 24    ; 
ISR_NOERR 25    ; 
ISR_NOERR 26    ; 
ISR_NOERR 27    ; 

ISR_NOERR 28    ; #HV — Hypervisor Injection Exception
ISR_ERR   29    ; #VC — VMM Communication Exception
ISR_ERR   30    ; #SX — Security Exception
ISR_NOERR 31    ; 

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


section .rodata

global isr_stub_table

isr_stub_table:
    dd isr0
    dd isr1
    dd isr2
    dd isr3
    dd isr4
    dd isr5
    dd isr6
    dd isr7
    dd isr8
    dd isr9
    dd isr10
    dd isr11
    dd isr12
    dd isr13
    dd isr14
    dd isr15
    dd isr16
    dd isr17
    dd isr18
    dd isr19
    dd isr20
    dd isr21
    dd isr22
    dd isr23
    dd isr24
    dd isr25
    dd isr26
    dd isr27
    dd isr28
    dd isr29
    dd isr30
    dd isr31
