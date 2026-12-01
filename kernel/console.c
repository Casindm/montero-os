#include "console.h"


void print_message(const char *message) 
{
    static int pointer = 0;
    volatile unsigned short *video = (volatile unsigned short *)0xB8000;

    for (unsigned int i = 0; message[i] != '\0'; i++) {
        video[pointer] = (0x0F << 8) | (unsigned char)message[i];
        pointer++;
    }
}


void print_hex32(uint32_t value)
{
    const char digits[] = "0123456789ABCDEF";
    char buffer[11];

    buffer[0] = '0';
    buffer[1] = 'x';

    for (int i = 0; i < 8; i++) {
        uint32_t shift = 28 - (i * 4);
        uint32_t digit = (value >> shift) & 0xF;

        buffer[i + 2] = digits[digit];
    }

    buffer[10] = '\0';

    print_message(buffer);
}
