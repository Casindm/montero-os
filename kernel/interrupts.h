#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stdint.h>

typedef struct {
    uint32_t edi, esi, ebp, esp;
    uint32_t ebx, edx, ecx, eax;

    uint32_t vector;
    uint32_t error_code;

    uint32_t eip, cs, eflags;
} InterruptFrame;


_Static_assert(sizeof(InterruptFrame) == 52, "Invalid InterruptFrame size");

#endif
