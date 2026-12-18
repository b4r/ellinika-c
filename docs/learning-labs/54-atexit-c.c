#include <stdio.h>
#include <stdlib.h>
static void last(void) { puts("cleanup"); }
int main(void) {
    if (atexit(last) != 0) return 1;
    puts("main");
}
