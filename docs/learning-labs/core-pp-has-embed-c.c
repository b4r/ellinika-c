#include <stdio.h>

int main(void) {
#ifdef __has_embed
#if __has_embed("data.bin") == __STDC_EMBED_FOUND__
#define DEMO_DATA 1
#endif
#endif
#ifdef DEMO_DATA
    static const unsigned char bytes[] = {
#embed "data.bin"
    };
    printf("%zu\n", sizeof bytes);
#else
    puts("no data");
#endif
    return 0;
}
