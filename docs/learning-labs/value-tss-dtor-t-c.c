#include <stdio.h>
#include <threads.h>

static void clear_value(void *data) { *(int *)data = 0; }

int main(void) {
    tss_dtor_t reset = clear_value;
    int number = 4;
    reset(&number);
    printf("%d\n", number);
    return 0;
}
