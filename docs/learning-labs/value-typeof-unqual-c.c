#include <stdio.h>

int main(void) {
    const int first = 5;
    typeof_unqual(first) value = first;
    ++value;
    printf("%d\n", value);
    return 0;
}
