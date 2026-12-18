#include <stdio.h>
#include <threads.h>
static once_flag once = ONCE_FLAG_INIT;
static int calls;
static void setup(void) { ++calls; }
int main(void) {
    call_once(&once, setup);
    call_once(&once, setup);
    if (!(calls == 1)) return 1;
    puts("ok");
    return 0;
}
