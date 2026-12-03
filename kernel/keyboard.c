#include "keyboard.h"
#include "io.h"

#define KEYBOARD_DATA_PORT  0x60
#define PS2_DATA_PORT       0x60
#define PS2_STATUS_PORT     0x64
#define PS2_COMMAND_PORT    0x64

#define PS2_STATUS_OUTPUT_FULL  0x01
#define PS2_STATUS_INPUT_FULL   0x02

#define PS2_CMD_READ_CONFIG     0x20
#define PS2_CMD_WRITE_CONFIG    0x60
#define PS2_CMD_DISABLE_PORT1   0xAD
#define PS2_CMD_ENABLE_PORT1    0xAE

#define PS2_CONFIG_IRQ1          0x01
#define PS2_CONFIG_DISABLE_PORT1 0x10

#define PS2_TIMEOUT 100000

static bool ps2_wait_input_clear(void);
static bool ps2_wait_output_full(void);
static void ps2_flush_output(void);

static volatile uint8_t last_scancode = 0;


bool keyboard_init(void)
{
    last_scancode = 0;

    // Deshabilitar temporalmente el primer puerto PS/2.
    if (!ps2_wait_input_clear())
        return false;

    outb(PS2_COMMAND_PORT, PS2_CMD_DISABLE_PORT1);

    if (!ps2_wait_input_clear())
        return false;

    // Limpiamos el contenido previo del búfer de salida
    ps2_flush_output();

    // Solicitar el Command Byte.
    outb(PS2_COMMAND_PORT, PS2_CMD_READ_CONFIG);

    if (!ps2_wait_output_full())
        return false;

    uint8_t config = inb(PS2_DATA_PORT);

    // Habilitar IRQ1 y activar el reloj del primer puerto.
    config |= PS2_CONFIG_IRQ1;
    config &= ~PS2_CONFIG_DISABLE_PORT1;

    // Escribir el Command Byte modificado.
    if (!ps2_wait_input_clear())
        return false;

    outb(PS2_COMMAND_PORT, PS2_CMD_WRITE_CONFIG);

    if (!ps2_wait_input_clear())
        return false;

    outb(PS2_DATA_PORT, config);

    // Volver a habilitar el primer puerto PS/2.
    if (!ps2_wait_input_clear())
        return false;

    outb(PS2_COMMAND_PORT, PS2_CMD_ENABLE_PORT1);

    return true;
}


void keyboard_irq_handler(void)
{
    last_scancode = inb(KEYBOARD_DATA_PORT);
}


uint8_t keyboard_get_last_scancode(void)
{
    return last_scancode;
}


static bool ps2_wait_input_clear(void)
{
    for (uint32_t i = 0; i < PS2_TIMEOUT; i++)
    {
        if (!(inb(PS2_STATUS_PORT) & PS2_STATUS_INPUT_FULL))
            return true;
    }

    return false;
}


static bool ps2_wait_output_full(void)
{
    for (uint32_t i = 0; i < PS2_TIMEOUT; i++)
    {
        if (inb(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_FULL)
            return true;
    }

    return false;
}


static void ps2_flush_output(void)
{
    for (uint32_t i = 0; i < PS2_TIMEOUT; i++)
    {
        if (!(inb(PS2_STATUS_PORT) & PS2_STATUS_OUTPUT_FULL))
            break;

        (void)inb(PS2_DATA_PORT);
    }
}
