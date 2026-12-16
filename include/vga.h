#ifndef VGA_H
#define VGA_H

#include "types.h"

typedef enum {
    VGAT_COL_BLACK      = 0b0000,
    VGAT_COL_BLUE       = 0b0001,
    VGAT_COL_GREEN      = 0b0010,
    VGAT_COL_CYAN       = 0b0011,
    VGAT_COL_RED        = 0b0100,
    VGAT_COL_MAGENTA    = 0b0101,
    VGAT_COL_BROWN      = 0b0110,
    VGAT_COL_LIGHTGRAY  = 0b0111,
    VGAT_COL_DARKGRAY   = 0b1000,
    VGAT_COL_LIGHTBLUE  = 0b1001,
    VGAT_COL_LIGHTGREEN = 0b1010,
    VGAT_COL_LIGHTCYAN  = 0b1011,
    VGAT_COL_LIGHTRED   = 0b1100,
    VGAT_COL_PINK       = 0b1101,
    VGAT_COL_YELLOW     = 0b1110,
    VGAT_COL_WHITE      = 0b1111
} vgat_col_e;


    
/*
 * vgat_putc
 *
 * Writes a single character to VGA text memory at the current cursor
 * position (x, y) using the active attribute byte, advancing the cursor
 * and handling control characters or line wrapping/scrolling as implemented.
 *
 * Parameters:
 *   ch - Character byte to output at the current cursor position.
 */
void vgat_putc (char ch);

/*
 * vgat_puts
 *
 * Writes const char string to VGA text memory at the current cursor
 * position (x, y) using the active attribute byte, advancing the cursor
 * and handling control characters or line wrapping/scrolling as implemented.
 *
 * Parameters:
 *   str - const char pointer
 */
void vgat_puts (const char *str);

/*
 * vgat_write
 *
 * Writes len bytes from data to vgat
 *
 * Parameters:
 *   data - const char pointer to bytes to be written
 *   len - how many bytes to write
 */
void vgat_write (const char *data, size_t len);

/*
 * vgat_set_attr
 *
 * Sets the active VGA text attribute byte (foreground and background color
 * bits) used for subsequent character writes.
 *
 * Parameters:
 *   attr - Packed 8-bit VGA attribute byte ((bg << 4) | fg).
 */
void vgat_set_attr (vgat_col_e fg, vgat_col_e bg);

/*
 * vgat_cls
 *
 * Clears the VGA text screen using the active attribute byte and resets
 * the cursor position back to the top-left corner (0, 0).
 */
void vgat_cls (vgat_col_e bg);

/*
 * vgat_enable_cursor
 *
 * Call this to enable the vga text cursor (full block)
 */
void vgat_enable_cursor ();

/*
 * vgat_disable_cursor
 *
 * Call this to disable the vga text cursor
 */
void vgat_disable_cursor ();

/*
 * vgat_set_cursor_pos
 *
 * Sets the cursor pos to the passed in args
 *
 * Parameters:
 *   x - x value of the cursor
 *   y - y value of the cursor
 */
void vgat_set_cursor_pos (size_t x, size_t y);


#endif
