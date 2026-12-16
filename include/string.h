#ifndef STRING_H
#define STRING_H

#include "types.h"

void *memcpy (void *restrict dst, const void *restrict src, size_t n);

void *memset (void *ptr, uint8_t data, size_t n);

void *memmove (void *dst, void  *src, size_t n);


int memcmp (const void *s1, const void *s2, size_t n);



#endif

