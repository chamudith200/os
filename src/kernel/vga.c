#include "../../lib/vga.h"
#include "../../lib/types.h"

#define DIS_ROWS 25
#define DIS_COLS 80

volatile uint8_t *vgat = (volatile uint8_t *) 0xB8000;
static uint32_t cx = 0;
static uint32_t cy = 0;
static uint8_t ch_attr = 0x0F;


void vgat_putc(char ch) {
    uint32_t offset = (cy * DIS_COLS + cx++) * 2;
    if (cx >= DIS_COLS) {
        cx = 0;
        cy++;
    }
    switch (ch) {
        case '\n':
            cx = 0;
            cy++;
            break;
        case '\t':
            cx += 4;
            break;
        case '\r':
            cx = 0;
            break;
        default:
            vgat[offset] = ch;
            break;

    }
    vgat[offset + 1] = ch_attr;
}

void vgat_puts (const char *str) {
    for (int i = 0; ; i++) {
        if (str[i] == '\0') return;
        vgat_putc(str[i]);
    }
}


void vgat_set_attr (uint8_t attr) {
    ch_attr = attr;
}

void vgat_cls () {
    cx = cy = 0;
    ch_attr = 0;
    for (int i = 0; i < DIS_ROWS * DIS_COLS; i++) {
        vgat_putc(0);
    }
    cx = cy = 0;
}

