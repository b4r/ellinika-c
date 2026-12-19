#include <stdio.h>

int main(void) {
    double value = 2.5;
    puts(_Generic(value, int: "integer", double: "double", default: "other"));
    return 0;
}
