#include "pit.h"
#include "io.h"

#define PIT_COMMAND_PORT  0x43
#define PIT_CHANNEL0_PORT 0x40

#define PIT_INPUT_FREQUENCY 1193182

static volatile uint32_t ticks = 0;


void pit_init(uint32_t frequency)
{
    if (frequency == 0)
        return;

    uint32_t divisor = PIT_INPUT_FREQUENCY / frequency;

    // Channel 0, low/high byte, mode 3, binary.
    outb(PIT_COMMAND_PORT, 0x36);

    // Enviar divisor: primero byte bajo, después byte alto.
    outb(PIT_CHANNEL0_PORT, (uint8_t)(divisor & 0xFF));
    outb(PIT_CHANNEL0_PORT, (uint8_t)((divisor >> 8) & 0xFF));
}


void pit_irq_handler(void)
{
    ticks++;
}


uint32_t pit_get_ticks(void)
{
    return ticks;
}
