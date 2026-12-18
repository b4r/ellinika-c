#include <stdckdint.h>
#include <limits.h>
#include <stdio.h>
int main(void) { int result=0; bool overflow=ckd_add(&result,INT_MAX,1); printf("overflow=%d\n",overflow); return 0; }
