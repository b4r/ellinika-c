/* Test-only operations for the sizes and live pointers in these labs. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static inline size_t lab_memalignment(const void *p) {
    uintptr_t n = (uintptr_t)p;
    return (size_t)(n & (0 - n));
}
static inline void lab_free_sized(void *p, size_t n) {
    if (n != sizeof(double)) abort();
    free(p);
}
static inline void lab_free_aligned_sized(void *p, size_t a, size_t n) {
    if (a != _Alignof(double) || lab_memalignment(p) < a) abort();
    lab_free_sized(p, n);
}
static inline void *lab_memset_explicit(void *p, int c, size_t n) {
    volatile unsigned char *b = p;
    for (size_t i = 0; i < n; ++i) b[i] = (unsigned char)c;
    return p;
}
