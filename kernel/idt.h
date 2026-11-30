#ifndef IDT_H
#define IDT_H

#define IDT_ENTRIES 256

#include <stdint.h>


typedef struct
{
    uint16_t offset_low;
    uint16_t selector;
    uint8_t  reserved;
    uint8_t  type_attributes;
    uint16_t offset_high;
} __attribute__((packed)) IdtEntry;


typedef struct
{
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) IdtDescriptor;


typedef struct {
    uint32_t edi;
    uint32_t esi;
    uint32_t ebp;
    uint32_t esp;
    uint32_t ebx;
    uint32_t edx;
    uint32_t ecx;
    uint32_t eax;

    uint32_t vector;
    uint32_t error_code;

    uint32_t eip;
    uint32_t cs;
    uint32_t eflags;
} InterruptFrame;


void idt_init(void);


void idt_set_gate(
    uint8_t vector,
    void (*handler)(void),
    uint16_t selector,
    uint8_t type_attributes
);


void exception_handler(InterruptFrame *frame);
void exception_divide_by_zero(void);
void exception_general_protection_fault(uint32_t error_code);
static void trigger_divide_by_zero(void);
static void trigger_general_protection_fault(void);

_Static_assert(sizeof(IdtEntry) == 8, "IdtEntry must be 8 bytes");
_Static_assert(sizeof(IdtDescriptor) == 6, "IdtDescriptor must be 6 bytes");

#endif
