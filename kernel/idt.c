#include "idt.h"

extern void isr0(void);
extern void isr13(void);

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

    idt_set_gate(0, isr0, 0x08, 0x8E);
    idt_set_gate(13, isr13, 0x08, 0x8E);

    __asm__ volatile ("lidt %0" : : "m"(descriptor));
}


void exception_handler(InterruptFrame *frame)
{
    if (frame->vector == 0) {
        exception_divide_by_zero();
    }

    if (frame->vector == 13) {
        exception_general_protection_fault(frame->error_code);
    }

    while (1) {
        __asm__ volatile ("hlt");
    }
}
