/* Use unsigned wide intermediates even for char and short. No shift by width. */
#include <limits.h>
#include <stdint.h>
#include <stdbit.h>
#define LAB_ROTATE(T, S, W)                                                   \
    static inline T lab_stdc_rotate_left_##S(T x, unsigned count) {            \
        unsigned k = count % (W);                                             \
        uintmax_t u = x;                                                      \
        return k ? (T)((u << k) | (u >> ((W)-k))) : x;                         \
    }                                                                         \
    static inline T lab_stdc_rotate_right_##S(T x, unsigned count) {           \
        return lab_stdc_rotate_left_##S(x, (W) - count % (W));                 \
    }
LAB_ROTATE(unsigned char, uc, UCHAR_WIDTH)
LAB_ROTATE(unsigned short, us, USHRT_WIDTH)
LAB_ROTATE(unsigned int, ui, UINT_WIDTH)
LAB_ROTATE(unsigned long, ul, ULONG_WIDTH)
LAB_ROTATE(unsigned long long, ull, ULLONG_WIDTH)
#undef LAB_ROTATE
#define LAB_DISPATCH(x, op) _Generic((x), unsigned char: op##_uc, \
    unsigned short: op##_us, unsigned int: op##_ui, unsigned long: op##_ul, \
    unsigned long long: op##_ull)
#define lab_stdc_rotate_left(x,n) LAB_DISPATCH(x,lab_stdc_rotate_left)((x),(n))
#define lab_stdc_rotate_right(x,n) LAB_DISPATCH(x,lab_stdc_rotate_right)((x),(n))
