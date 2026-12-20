#include <stdio.h>

int main(void) {
    puts(FOPEN_MAX > 0 ? "yes" : "no");
    return 0;
}
