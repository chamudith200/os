#include "vga.h"
#include "types.h"
#include "io.h"

#define DIS_ROWS 25
#define DIS_COLS 80

#define VGA_TEXT_BUFF 0xB8000

static struct {
    volatile uint16_t *vgat_buff;
    uint32_t cx, cy;
    uint8_t ch_attr;
    uint8_t cursor_on;
}vga_s = { (volatile uint16_t *)VGA_TEXT_BUFF, 0, 0, 0x0F , 1};


static uint16_t cell (char ch) {
    return ((uint16_t) vga_s.ch_attr) << 8 | (uint8_t) ch;
}

static void scroll (void) {
    for (int row = 1; row < DIS_ROWS; row++) {
        for (int col = 0; col < DIS_COLS; col++) {
            vga_s.vgat_buff[(row - 1) * DIS_COLS + col] = vga_s.vgat_buff[row * DIS_COLS + col];
        }
    }
    for (int i = 0; i < DIS_COLS; i++) {
        vga_s.vgat_buff[(DIS_ROWS - 1) * DIS_COLS + i] = cell(' ');
    }
    vga_s.cy = DIS_ROWS - 1;
}

void vgat_enable_cursor () {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 0x0);

    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 0xF);
}

void vgat_disable_cursor () {
    outb(0x3D4, 0x0A);
    outb(0x3D5, 0x20);
}

static void vgat_update_cursor_pos () {
    uint16_t pos = vga_s.cy * DIS_COLS + vga_s.cx;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t) (pos& 0xFF));

    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t) ((pos >> 8) & 0xFF));
}


void vgat_set_cursor_pos (size_t x, size_t y) {
    if (x >= DIS_COLS || y >= DIS_ROWS) return;

    vga_s.cx = x;
    vga_s.cy = y;

    vgat_update_cursor_pos();
}


void vgat_putc(char ch) {
    switch (ch) {
        case '\n': vga_s.cx = 0; vga_s.cy++; break;
        case '\r': vga_s.cx = 0; break;
        case '\t': vga_s.cx = (vga_s.cx + 4) & ~3u; break;
        case '\b': {
            if (vga_s.cx > 0) {
                vga_s.cx--;
                vga_s.vgat_buff[vga_s.cy * DIS_COLS + vga_s.cx] = cell(' ');
            }
            break;
        }
        default:
            vga_s.vgat_buff[vga_s.cy * DIS_COLS + vga_s.cx] = cell(ch);
            vga_s.cx++;
            break;
    }

    if (vga_s.cx >= DIS_COLS) {
        vga_s.cx = 0;
        vga_s.cy++;
    }

    if (vga_s.cy >= DIS_ROWS) scroll();
    vgat_update_cursor_pos();
}

void vgat_puts (const char *str) {
    for (size_t i = 0; ; i++) {
        if (str[i] == '\0') return;
        vgat_putc(str[i]);
    }
}

void vgat_write (const char *data, size_t len) {
   for (size_t i = 0; i < len; i++) {
       vgat_putc(data[i]);
   }
}


void vgat_set_attr (vgat_col_e fg, vgat_col_e bg) {
    vga_s.ch_attr = (uint8_t) ((bg & 0x07) << 4) | (fg & 0x0F);
}

void vgat_cls (vgat_col_e bg) {
    vga_s.ch_attr  = (uint8_t) ((vga_s.ch_attr & 0x0F) | ((bg & 0x07) << 4));
    for (int i = 0; i < DIS_ROWS * DIS_COLS; i++) {
        vga_s.vgat_buff[i] = cell(' ');
    }
    vga_s.cx = vga_s.cy = 0;
    vgat_update_cursor_pos();
}

