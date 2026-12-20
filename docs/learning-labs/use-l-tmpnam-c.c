#include <stdio.h>

int main(void) {
    puts(L_tmpnam > 0 ? "yes" : "no");
    return 0;
}
