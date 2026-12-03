#ifndef PIC_H
#define PIC_H

#include "interrupts.h"
#include <stdint.h>
#include <stdbool.h>

void pic_init(void);
void pic_send_eoi(uint8_t irq);
void irq_handler(InterruptFrame *frame);
void pic_set_mask(uint8_t irq, bool masked);

#endif