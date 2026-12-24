/**
 * @file crt\memcpy.c
 * @brief memcpy
 */

#include <stddef.h>

#pragma function(memcpy)

void *memcpy(void *dest, const void *src, size_t count) {
    unsigned char *d = (unsigned char *)dest;
    const unsigned char *s = (const unsigned char *)src;

    while (count--) *d++ = *s++;

    return dest;
}
