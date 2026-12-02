#include "console.h"


void print_message(const char *message) 
{
    // Declaramos un cursor que almacena la posición
    // Entre cada llamada a la función
    static int cursor = 0;
    // Comunicación hardware MMIO
    // Acceder a dispositivos por direcciones de memoria mapeadas
    // Cada valor de video son 2 bytes (short int)
    volatile unsigned short *video = (volatile unsigned short *)0xB8000;

    // Recorremos el mensaje lo enviamos a pantalla y avanzamos cursor
    for (unsigned int i = 0; message[i] != '\0'; i++) {
        // Se envían 2 bytes (short int): Contraste + Caracter ASCII
        video[cursor] = (0x0F << 8) | (unsigned char)message[i];
        cursor++;
    }
}


void print_hex32(uint32_t value)
{
    // Definimos los dígitos Hex
    const char digits[] = "0123456789ABCDEF";
    // Buffer para almacenar direcciones de hasta 32bits
    char buffer[11];

    // Base Hex
    buffer[0] = '0';
    buffer[1] = 'x';

    // Establecemos los 8 nibbles de la dirección (8x4=32)
    for (int i = 0; i < 8; i++) {
        // Calculamos la posición del nibble
        // Y nos desplazamos de izq a der (MSB -> LSB)
        // Aplicamos máscara para seleccionar 4bits
        uint32_t shift = 28 - (i * 4);
        uint32_t digit = (value >> shift) & 0xF;

        buffer[i + 2] = digits[digit];
    }

    // String finalizada en 0x00
    buffer[10] = '\0';

    print_message(buffer);
}
