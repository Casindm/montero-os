#include "idt.h"
#include "console.h"

static void trigger_divide_by_zero(void);
static void trigger_general_protection_fault(void);
static void trigger_invalid_opcode(void);

void kernel_main(void)
{
    // Definimos la IDT y Excepciones de CPU
    idt_init();

    print_message("Testing IDT...");
    // trigger_divide_by_zero();
    // trigger_general_protection_fault();
    trigger_invalid_opcode();

    halt();
}


static void trigger_divide_by_zero(void)
{
    __asm__ volatile (
        "xorl %%edx, %%edx\n\t"
        "movl $1, %%eax\n\t"
        "xorl %%ecx, %%ecx\n\t"
        "divl %%ecx\n\t"
        :
        :
        : "eax", "ecx", "edx", "cc"
    );
}


static void trigger_general_protection_fault(void)
{
    __asm__ volatile (
        "movw $0x18, %%ax\n\t"
        "movw %%ax, %%ds\n\t"
        :
        :
        : "eax"
    );
}


static void trigger_invalid_opcode(void)
{
    __asm__ volatile ("ud2");
}

void halt(void)
{
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}
