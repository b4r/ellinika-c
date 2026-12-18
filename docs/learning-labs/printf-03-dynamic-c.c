#include <stdio.h>
int main(void) {
    int width = 10;
    int digits = 3;
    double measurement = 3.141592653589793;
    printf("|%*.*f|\n", width, digits, measurement);
    return 0;
}
