#include <stdarg.h>
#include <stdio.h>
static int total(int n, ...) { va_list a; va_start(a,n); int sum=0; for(int i=0;i<n;i++) sum+=va_arg(a,int); va_end(a); return sum; }
int main(void) { printf("%d\n",total(3,2,3,4)); return 0; }
