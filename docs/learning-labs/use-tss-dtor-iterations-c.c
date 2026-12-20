#include <stdio.h>
#include <threads.h>

int main(void) {
    puts(TSS_DTOR_ITERATIONS > 0 ? "yes" : "no");
    return 0;
}
