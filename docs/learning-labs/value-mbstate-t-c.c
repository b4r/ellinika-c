#include <stdio.h>
#include <wchar.h>

int main(void) {
    mbstate_t state = {0};
    printf("%d\n", mbsinit(&state) != 0);
    return 0;
}
