#ifndef PIC_H
#define PIC_H

#include "interrupts.h"
#include <stdint.h>

void pic_init(void);
void pic_send_eoi(uint8_t irq);
void irq_handler(InterruptFrame *frame);

#endif