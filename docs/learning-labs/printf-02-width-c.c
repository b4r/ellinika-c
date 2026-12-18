#include <stdio.h>
int main(void) {
    double cost = 12.3456;
    printf("|%8.2f|\n", cost);
    printf("|%-8.2f|\n", cost);
    printf("|%.3s|\n", "Athens");
    return 0;
}
