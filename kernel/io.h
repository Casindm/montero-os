#ifndef IO_H
#define IO_H

#include <stdint.h>


// Envía el byte al puerto indicado
static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile (
        "outb %0, %1"
        :
        : "a"(value), "Nd"(port)
    );
}


// Lee un byte del puerto indicado
static inline uint8_t inb(uint16_t port)
{
    uint8_t value;

    __asm__ volatile (
        "inb %1, %0"
        : "=a"(value)
        : "Nd"(port)
    );

    return value;
}


// Pausa entre operaciones Hardware
static inline void io_wait(void)
{
    outb(0x80, 0);
}

#endif
