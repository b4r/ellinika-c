/* GCC decimal arithmetic on the exact, small, finite values in these labs.
   This is not a general decimal math library. In particular multiply-add and
   square root are only exercised where intermediates are exactly representable. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <tgmath.h>
#ifndef __DECIMAL_BID_FORMAT__
#error These decimal64 exponent tests require GCC BID encoding
#endif
#define LAB_DEC(T, P)                                                         \
    static inline T lab_##P##add(_Decimal128 x, _Decimal128 y) {return (T)(x+y);} \
    static inline T lab_##P##sub(_Decimal128 x, _Decimal128 y) {return (T)(x-y);} \
    static inline T lab_##P##mul(_Decimal128 x, _Decimal128 y) {return (T)(x*y);} \
    static inline T lab_##P##div(_Decimal128 x, _Decimal128 y) {return (T)(x/y);} \
    static inline T lab_##P##fma(_Decimal128 x, _Decimal128 y, _Decimal128 z) { \
        return (T)(x*y+z);                                                    \
    }                                                                         \
    static inline T lab_##P##sqrt(_Decimal128 x) {                             \
        return (T)sqrtl((long double)x);                                      \
    }
LAB_DEC(_Decimal32, d32)
LAB_DEC(_Decimal64, d64)
#undef LAB_DEC
/* GCC libbid decimal64, finite encodings. See gcc/libgcc/config/libbid/bid_internal.h. */
static inline long long lab_llquantexp(_Decimal64 x) {
    uint64_t bits;
    static_assert(sizeof x == sizeof bits);
    memcpy(&bits, &x, sizeof bits);
    if (((bits >> 58) & 31u) >= 30u) abort();
    unsigned shift = ((bits >> 61) & 3u) == 3u ? 51 : 53;
    return (long long)((bits >> shift) & 1023u) - 398;
}
static inline _Decimal64 lab_quantum(_Decimal64 x) {
    long long n = lab_llquantexp(x);
    _Decimal64 unit = 1E0DD;
    for (; n > 0; --n) unit *= 1E1DD;
    for (; n < 0; ++n) unit *= 1E-1DD;
    return unit;
}
static inline int lab_samequantum(_Decimal64 x, _Decimal64 y) {
    return lab_llquantexp(x) == lab_llquantexp(y);
}
static inline _Decimal64 lab_quantize(_Decimal64 x, _Decimal64 y) {
    /* Lab inputs are exact multiples. Reject rounding and out-of-range cases. */
    _Decimal64 unit = lab_quantum(y), ratio = x / unit;
    if (ratio > 9999999E0DD || ratio < -9999999E0DD || ratio != (int)ratio) abort();
    return (_Decimal64)(int)ratio * unit;
}
