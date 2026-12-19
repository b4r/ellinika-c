#include <stdio.h>
#include <threads.h>

static int worker(void *data) { return *(int *)data + 1; }

int main(void) {
    thrd_start_t start = worker;
    int number = 4;
    printf("%d\n", start(&number));
    return 0;
}
