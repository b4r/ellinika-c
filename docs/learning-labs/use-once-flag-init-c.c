#include <stdio.h>
#include <threads.h>

static void start(void) { puts("once"); }

int main(void) {
    static once_flag flag = ONCE_FLAG_INIT;
    call_once(&flag, start);
    call_once(&flag, start);
    return 0;
}
