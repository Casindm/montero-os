#include "idt.h"
#include "console.h"

extern void (*isr_stub_table[32])(void);
extern void (*irq_stub_table[16])(void);

static IdtEntry idt[IDT_ENTRIES];


void idt_set_gate(
    uint8_t vector,
    void (*handler)(void),
    uint16_t selector,
    uint8_t type_attributes
)
{
    uint32_t address = (uint32_t)(uintptr_t)handler;

    idt[vector].offset_low = address & 0xFFFF;
    idt[vector].selector = selector;
    idt[vector].reserved = 0;
    idt[vector].type_attributes = type_attributes;
    idt[vector].offset_high = (address >> 16) & 0xFFFF;
}


void idt_init(void)
{
    IdtDescriptor descriptor;

    descriptor.limit = sizeof(idt) - 1;
    descriptor.base = (uint32_t)(uintptr_t)idt;

    for (uint32_t i = 0; i < 32; i++) {
        idt_set_gate(
            i,
            isr_stub_table[i],
            0x08,
            0x8E
        );
    }

    for (uint32_t i = 0; i < 16; i++) {
        idt_set_gate(
            32 + i,
            irq_stub_table[i],
            0x08,
            0x8E
        );
    }

    __asm__ volatile (
        "lidt %0" 
        : 
        : 
        "m"(descriptor)
    );
}


void exception_handler(InterruptFrame *frame)
{
    print_message("EXCEPTION: ");
    print_hex32(frame->vector);

    print_message("EIP: ");
    print_hex32(frame->eip);

    print_message("ERROR: ");
    print_hex32(frame->error_code);

    halt();
}
