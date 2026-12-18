#include <stdio.h>
#include <string.h>
int main(void) {
    char out[5];
    char input[6];
    volatile size_t n = 5;
    memcpy(input, "hello", n + 1);
    int needed = snprintf(out, sizeof out, "%s", input);
    printf("%s %d\n", out, needed);
}
