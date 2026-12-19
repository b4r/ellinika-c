#include <stdio.h>

int main(void) {
    int code = 4;
    switch (code) {
        case 1: puts("one"); break;
        case 2: puts("two"); break;
        default: puts("other");
    }
    return 0;
}
