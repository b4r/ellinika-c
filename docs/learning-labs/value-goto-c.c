#include <stdio.h>

int main(void) {
    int data[] = {2, 3};
    for (int i = 0; i < 2; ++i) {
        if (data[i] == 3) goto found;
    }
    return 1;
    found:
    puts("found");
    return 0;
}
