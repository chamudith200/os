#include "kprintf.h"
#include "vga.h"
#include "types.h"
#include <stdarg.h>

void kprintf (const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    kvprintf(vgat_putc, fmt, args);
    va_end(args);
}

void kvprintf_str (void (*putc_fn)(char), const char *s);


void kvprintf (void (*putc_fn)(char), const char *fmt, va_list args) {
    size_t i = 0;
    while (fmt[i] != '\0') {
        if (fmt[i] != '%') {
            putc_fn(fmt[i]);
            i++;
            continue;
        }

        switch (fmt[i + 1]) {
            case 'c':
                char c = va_arg(args, int);
                putc_fn(c);
                i += 2;
                break;

            case 's':
                const char *s = va_arg(args, const char *);
                kvprintf_str(putc_fn, s);
                i += 2;
                break;

            default:
                putc_fn(fmt[i]);
                i++;
                break;

        }              
    }
}

void kvprintf_str (void (*putc_fn)(char), const char *s) {
    for (size_t i = 0; s[i] != '\0'; i++) {
        putc_fn(s[i]);
    }
}
