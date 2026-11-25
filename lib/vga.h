#ifndef VGA_H
#define VGA_H

#include "types.h"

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
 * vgat_set_attr
 *
 * Sets the active VGA text attribute byte (foreground and background color
 * bits) used for subsequent character writes.
 *
 * Parameters:
 *   attr - Packed 8-bit VGA attribute byte ((bg << 4) | fg).
 */
void vgat_set_attr (uint8_t attr);

/*
 * vgat_cls
 *
 * Clears the VGA text screen using the active attribute byte and resets
 * the cursor position back to the top-left corner (0, 0).
 */
void vgat_cls ();


#endif