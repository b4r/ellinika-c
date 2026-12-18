#include <stdio.h>
int main(void) {
    const char *user_text = "100% Greek";
    int written = printf("Message: %s\n", user_text);
    if (written < 0) return 1;
    printf("Characters written: %d\n", written);
    return 0;
}
