#include "serial.h"
#include "types.h"
#include "io.h"


#define COM1 0x3F8

void serial_init (void) {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x01);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x03);
}

static void serial_write_byte (char c) {
    while (!(inb(COM1 + 5) & 0x20)) ;
    outb(COM1, c);
}

void serial_putc (char c) {
    if (c == '\n')
        serial_write_byte('\r');
    serial_write_byte(c);
}
