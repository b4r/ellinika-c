#include <fenv.h>
#include <stdio.h>
int main(void) { int mode=fegetround(); printf("%s\n",mode==-1?"unsupported":"rounding mode available"); return 0; }
