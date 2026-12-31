#include "kprintf.h"
#include "vga.h"
#include "types.h"
#include "serial.h"

#include <stdarg.h>

static void kprintf_vgat_serial_putc (char c) {
    vgat_putc(c);
    serial_putc(c);
}

void kprintf (const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    kvprintf(kprintf_vgat_serial_putc, fmt, args);
    va_end(args);
}

void kvprintf_str (void (*putc_fn)(char), const char *s);
void kvprintf_uint (void (*putc_fn)(char), uint32_t n, uint32_t base, uint8_t is_capital); 

void kvprintf (void (*putc_fn)(char), const char *fmt, va_list args) {
    size_t i = 0;
    while (fmt[i] != '\0') {
        if (fmt[i] != '%') {
            putc_fn(fmt[i]);
            i++;
            continue;
        }

        switch (fmt[i + 1]) {
            case 'c': {
                char c = va_arg(args, int);
                putc_fn(c);
                i += 2;
                break;
            }

            case 's': {
                const char *s = va_arg(args, const char *);
                kvprintf_str(putc_fn, s);
                i += 2;
                break;
            }

            case '%': {
                putc_fn('%');
                i += 2;
                break;
            }

            case 'd':
            case 'i': {
                int n = va_arg(args, int);
                uint32_t msg = n;
                if (n < 0) {
                    putc_fn('-');
                    msg = 0u - msg;
                }
                kvprintf_uint(putc_fn, msg, 10, 0);
                i += 2;
                break;
            }
            
            case 'u': {
                uint32_t n = va_arg(args, uint32_t);
                kvprintf_uint(putc_fn, n, 10, 0);
                i += 2;
                break;
            }

            case 'x': {
                uint32_t n = va_arg(args, uint32_t);
                kvprintf_uint(putc_fn, n, 16, 0);
                i += 2;
                break;
            }

            case 'X': {
                uint32_t n = va_arg(args, uint32_t);
                kvprintf_uint(putc_fn, n, 16, 1);
                i += 2;
                break;
            }

            case 'p': {
                putc_fn('0');
                putc_fn('x');
                uint32_t n = va_arg(args, uint32_t);
                kvprintf_uint(putc_fn, n, 16, 0);
                i += 2;
                break;
            }


            default: {
                putc_fn(fmt[i]);
                i++;
                break;
            }

        }              
    }
}

void kvprintf_str (void (*putc_fn)(char), const char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        putc_fn(s[i]);
    }
}

void kvprintf_uint (void (*putc_fn)(char), uint32_t n, uint32_t base, uint8_t is_capital) {
    const char *simple = "0123456789abcdef";
    const char *capital = "0123456789ABCDEF";
    const char *numbers = is_capital ? capital : simple;

    char tmp[64];
    uint32_t number = n; 
    size_t ct = 0;
    do {
        uint32_t rem = number % base;
        tmp[ct++] = numbers[rem];
        number /= base;
    } while (number > 0);
    
    for (size_t i = ct; i > 0; i--) {
        putc_fn(tmp[i - 1]);
    }
}
