#include <time.h>
#include <stdio.h>
int main(void) { time_t now=time(NULL); if(now==(time_t)-1) return 1; puts("time available");return 0; }
