#include "pic.h"
#include "io.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21

#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

#define PIC_INIT     0x11
#define PIC_MODE_8086 0x01

void pic_init(void)
{
    // ICW1: Inicializa configuración
    // PIC requiere 3 ICW más para su configuración
    outb(PIC1_COMMAND, PIC_INIT);
    io_wait();
    outb(PIC2_COMMAND, PIC_INIT);
    io_wait();

    // ICW2: vectores base
    // Remapea las interrupciones (0x20-0x2F)
    outb(PIC1_DATA, 0x20);
    io_wait();
    outb(PIC2_DATA, 0x28);
    io_wait();

    // ICW3: conexión maestro-esclavo
    outb(PIC1_DATA, 0x04);
    io_wait();
    outb(PIC2_DATA, 0x02);
    io_wait();

    // ICW4: modo compatible 8086
    outb(PIC1_DATA, PIC_MODE_8086);
    io_wait();
    outb(PIC2_DATA, PIC_MODE_8086);
    io_wait();

    // Enmascarar todas las IRQ por ahora
    // 0 - Activada
    // 1 - Enmascarada
    outb(PIC1_DATA, 0xFF);
    outb(PIC2_DATA, 0xFF);
}
