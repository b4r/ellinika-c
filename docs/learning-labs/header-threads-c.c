#include <threads.h>
#include <stdio.h>
static int worker(void *data) { int *n=data; *n=42; return 0; }
int main(void) { thrd_t thread; int n=0,rc=0; if(thrd_create(&thread,worker,&n)!=thrd_success)return 1; if(thrd_join(thread,&rc)!=thrd_success)return 1; printf("%d\n",n);return rc; }
