#include <stdio.h>
#include <threads.h>

static int count;
static void setup(void) { ++count; }

int main(void) {
    static once_flag flag = ONCE_FLAG_INIT;
    call_once(&flag, setup);
    call_once(&flag, setup);
    printf("%d\n", count);
    return 0;
}
