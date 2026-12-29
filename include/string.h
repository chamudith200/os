#ifndef STRING_H
#define STRING_H

#include "types.h"

/*
 * memcpy
 *
 * Copies n bytes from src to dst. The memory regions must not overlap;
 * use memmove if they may overlap.
 *
 * Parameters:
 *   dst - Pointer to the destination buffer.
 *   src - Pointer to the source buffer.
 *   n   - Number of bytes to copy.
 *
 * Returns:
 *   The original dst pointer.
 */
void *memcpy (void *restrict dst, const void *restrict src, size_t n);

/*
 * memset
 *
 * Fills the first n bytes of the memory area pointed to by ptr with
 * the byte value data.
 *
 * Parameters:
 *   ptr  - Pointer to the memory area to fill.
 *   data - Byte value to write to each position.
 *   n    - Number of bytes to set.
 *
 * Returns:
 *   The original ptr pointer.
 */
void *memset (void *ptr, uint8_t data, size_t n);

/*
 * memmove
 *
 * Copies n bytes from src to dst. Safely handles overlapping memory
 * regions by choosing the copy direction based on the relative addresses.
 *
 * Parameters:
 *   dst - Pointer to the destination buffer.
 *   src - Pointer to the source buffer.
 *   n   - Number of bytes to copy.
 *
 * Returns:
 *   The original dst pointer.
 */
void *memmove (void *dst, const void *src, size_t n);

/*
 * memcmp
 *
 * Compares the first n bytes of the memory areas s1 and s2 as unsigned
 * bytes (uint8_t).
 *
 * Parameters:
 *   s1 - Pointer to the first memory area.
 *   s2 - Pointer to the second memory area.
 *   n  - Number of bytes to compare.
 *
 * Returns:
 *   0 if all n bytes are equal, a negative value if the first differing
 *   byte in s1 is less than in s2, or a positive value if greater.
 */
int memcmp (const void *s1, const void *s2, size_t n);

#endif
