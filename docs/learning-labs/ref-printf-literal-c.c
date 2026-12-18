#include <stdio.h>
int main(void) {
    const char *text = "rate: 25%";
    if (printf("%s\n", text) < 0) return 1;
    return 0;
}
