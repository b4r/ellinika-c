#include <stdio.h>

int points = 3;

int main(void) {
    extern int points;
    points += 2;
    printf("%d\n", points);
    return 0;
}
