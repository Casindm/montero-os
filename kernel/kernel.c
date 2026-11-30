#include "idt.h"

void print_message(const char *message);
void print_hex32(uint32_t value);
void halt(void);


void kernel_main(void)
{
    idt_init();

    print_message("Testing IDT...");

    trigger_general_protection_fault();

    halt();
}


void print_message(const char *message) 
{
    volatile unsigned short *video = (volatile unsigned short *)0xB8000;

    for (unsigned int i = 0; message[i] != '\0'; i++) {
        video[i] = (0x0F << 8) | (unsigned char)message[i];
    }
}


static void print_hex32(uint32_t value)
{
    const char digits[] = "0123456789ABCDEF";
    char buffer[11];

    buffer[0] = '0';
    buffer[1] = 'x';

    for (int i = 0; i < 8; i++) {
        uint32_t shift = 28 - (i * 4);
        uint32_t digit = (value >> shift) & 0xF;

        buffer[i + 2] = digits[digit];
    }

    buffer[10] = '\0';

    print_message(buffer);
}


void exception_divide_by_zero(void)
{
    print_message("EXCEPTION: Division By Zero");
    halt();
}


void exception_general_protection_fault(uint32_t error_code)
{
    print_hex32(error_code);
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

void halt(void)
{
    while (1) {
        __asm__ volatile ("hlt");
    }
}
