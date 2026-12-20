#include <stdio.h>
#include <stdbit.h>

int main(void) {
    puts(__STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__ ? "yes" : "no");
    return 0;
}
