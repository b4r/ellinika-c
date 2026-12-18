#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
int main(void) { errno=0; char *end; (void)strtol("999999999999999999999999999999",&end,10); printf("%d\n",errno==ERANGE); return 0; }
