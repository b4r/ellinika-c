#include <stdio.h>
static int answer(void);

int main(void) {
    printf("%d\n", answer());
    return 0;
}

static int answer(void) { return 42; }
