#include "idt.h"
#include "pic.h"
#include "console.h"


void kernel_main(void)
{
    // Definimos la IDT y Excepciones de CPU (0x00-0x1F)
    idt_init();

    // Inicializamos el Controlador de Interrupciones
    // Remapeamos interrupciones hardware (0x20-0x2F)
    print_message("Initializing PIC...");
    pic_init();
    print_message("PIC remapped!");

    halt();
}


void halt(void)
{
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}
