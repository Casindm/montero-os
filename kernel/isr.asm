bits 32

section .text

extern exception_handler
extern irq_handler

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


%macro IRQ_STUB 1
global irq%1

irq%1:
    cli
    ; Las IRQ hardware no tienen error code de CPU.
    push dword 0
    ; Vector = 0x20 + número de IRQ.
    push dword (32 + %1)
    jmp irq_common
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


IRQ_STUB 0
IRQ_STUB 1
IRQ_STUB 2
IRQ_STUB 3
IRQ_STUB 4
IRQ_STUB 5
IRQ_STUB 6
IRQ_STUB 7
IRQ_STUB 8
IRQ_STUB 9
IRQ_STUB 10
IRQ_STUB 11
IRQ_STUB 12
IRQ_STUB 13
IRQ_STUB 14
IRQ_STUB 15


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

irq_common:
    ; Guardar registros generales.
    pushad

    ; Pasar el contexto a C.
    push esp
    call irq_handler
    add esp, 4

    ; Restaurar registros.
    popad
    ; Eliminar vector y error code ficticio.
    add esp, 8

    ; Volver al código interrumpido.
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


global irq_stub_table

irq_stub_table:
    dd irq0
    dd irq1
    dd irq2
    dd irq3
    dd irq4
    dd irq5
    dd irq6
    dd irq7
    dd irq8
    dd irq9
    dd irq10
    dd irq11
    dd irq12
    dd irq13
    dd irq14
    dd irq15
