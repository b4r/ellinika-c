#include <stdatomic.h>
#include <stdio.h>
int main(void) { atomic_int count=0; atomic_fetch_add(&count,2); printf("%d\n",atomic_load(&count)); return 0; }
