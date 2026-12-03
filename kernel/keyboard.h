#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include <stdbool.h>

bool keyboard_init(void);
void keyboard_irq_handler(void);
uint8_t keyboard_get_last_scancode(void);

#endif
