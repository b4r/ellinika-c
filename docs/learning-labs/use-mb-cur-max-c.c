#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main(void) {
    puts(MB_CUR_MAX <= MB_LEN_MAX ? "yes" : "no");
    return 0;
}
