#include <assert.h>
#include "math.h.inc"
#include "rotate.h.inc"
#include "memory.h.inc"
#include "decimal.h.inc"

int main(void) {
    assert(lab_pown(3, -1) == 1.0/3);
    assert(lab_compoundnf(1, 3) == 8);
    assert(lab_rootnl(16, 2) == 4);
    assert(lab_powr(4, 0.5) == 2);
    assert(lab_rsqrt(16) == 0.25);
    for (unsigned n = 0; n <= 130; ++n) {
        unsigned long long x = 0x8000000000000005ULL;
        assert(lab_stdc_rotate_right(lab_stdc_rotate_left(x,n), n) == x);
    }
    assert(lab_stdc_rotate_left_uc(128, 9) == 1);
    assert(lab_stdc_rotate_right_ui(1, 1) == UINT_MAX/2+1);
    assert(lab_stdc_rotate_right_us(1, USHRT_WIDTH) == 1);
    char b[] = "abc";
    assert(lab_memset_explicit(b+1,'z',1) == b+1 && strcmp(b,"azc")==0);
    _Alignas(16) char buf[16];
    assert(lab_memalignment(buf)>=16 && lab_memalignment(buf+4)==4);
    assert(lab_llquantexp(1.00DD) == -2 && lab_llquantexp(9999999999999999E0DD) == 0);
    assert(!lab_samequantum(1.0DD, 1.00DD));
    assert(lab_quantum(2E2DD)==100 && lab_quantum(2.00DD)==0.01DD);
    _Decimal64 y = lab_quantize(5.0DD, 2.00DD);
    assert(y==5 && lab_llquantexp(y)==-2);
    assert(lab_d32sqrt(9)==3 && lab_d64fma(2, 5, 1)==11);
    static_assert(_Generic(lab_d32mul(1,2), _Decimal32:1, default:0));
    static_assert(_Generic(lab_d64div(1,2), _Decimal64:1, default:0));
}
