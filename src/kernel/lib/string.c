#include "string.h"
#include "types.h"

void *memcpy (void *restrict dst, const void *restrict src, size_t n) {
    uint8_t *d = (uint8_t *) dst;
    const uint8_t *s = (const uint8_t *) src;
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    return dst;
}

void *memset (void *ptr, uint8_t data, size_t n) {
    uint8_t *d = (uint8_t *) ptr;
    for (size_t i = 0; i < n; i++) {
        d[i] = data;
    }
    return d;
}

void *memmove (void *dst, const void  *src, size_t n) {
    uint8_t *d = (uint8_t *) dst;
    const uint8_t *s = (uint8_t *) src;

    if (s == d || n == 0) {
        return dst;
    }

    if ((uintptr_t) d < (uintptr_t)s) {
        for (size_t i = 0; i < n; i++) {
            d[i] = s[i];
        }
    } else {
        for (size_t i = n; i > 0; i--) {
            d[i - 1] = s[i - 1];
        }
    }
    return d;
}


int memcmp (const void *s1, const void *s2, size_t n) {
    const uint8_t *src1 = (const uint8_t *) s1;
    const uint8_t *src2 = (const uint8_t *) s2;
    for (size_t i = 0; i < n; i++) {
        if (src1[i] != src2[i]) {
            return (int) src1[i] - (int) src2[i];
        }
    }
    return 0;
}



