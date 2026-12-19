#include <stdio.h>

int main(void) {
    const int first = 5;
    typeof(first) value = first;
    printf("%d\n", value);
    return 0;
}
