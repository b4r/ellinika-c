/* Positive finite lab inputs only. These identities do not model general
   domain errors, special values, huge exponents or rounding requirements. */
#include <math.h>
#define LAB_MATH(T, S, POWER, SQRT)                                          \
    static inline T lab_pown##S(T x, long long n) { return POWER(x, (T)n); }   \
    static inline T lab_powr##S(T x, T y) { return POWER(x, y); }             \
    static inline T lab_rootn##S(T x, long long n) { return POWER(x,(T)1/n); }\
    static inline T lab_rsqrt##S(T x) { return (T)1/SQRT(x); }                \
    static inline T lab_compoundn##S(T x, long long n) {                      \
        return POWER((T)1+x, (T)n);                                          \
    }
LAB_MATH(float, f, powf, sqrtf)
LAB_MATH(double, , pow, sqrt)
LAB_MATH(long double, l, powl, sqrtl)
#undef LAB_MATH
