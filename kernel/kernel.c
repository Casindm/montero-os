#include "idt.h"
#include "pic.h"
#include "pit.h"


void kernel_main(void)
{
    // Definimos la IDT y Excepciones de CPU (0x00-0x1F)
    idt_init();

    // Inicializamos el Controlador de Interrupciones
    pic_init();

    // Inicializamos las Interrupciones de Temporizador
    pit_init(100);

    // Desenmascaramos IRQ 0 del PIC
    pic_set_mask(0, false);

    // Activamos las interrupciones en la CPU
    __asm__ volatile("sti");

    while (1)
        __asm__ volatile("hlt");
}


void halt(void)
{
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}
