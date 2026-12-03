#include "idt.h"
#include "pic.h"
#include "pit.h"
#include "keyboard.h"
#include "console.h"


void kernel_main(void)
{
    // Definimos la IDT y Excepciones de CPU (0x00-0x1F)
    idt_init();

    // Inicializamos el Controlador de Interrupciones
    pic_init();

    // Inicializamos las Interrupciones de Temporizador
    pit_init(100);

    // Inicializamos las Interrupciones por Teclado
    if (!keyboard_init())
    {
        print_message("Keyboard initialization failed!");
        halt();
    }

    // Desenmascaramos IRQ 0 del PIC
    pic_set_mask(0, false);
    // Desenmascaramos IRQ 1 del Teclado
    pic_set_mask(1, false);

    print_message("Keyboard initialized!");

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
