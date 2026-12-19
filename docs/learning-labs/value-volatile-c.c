#include <stdio.h>

int main(void) {
    volatile int reading = 4;
    int saved = reading;
    printf("%d\n", saved);
    return 0;
}
