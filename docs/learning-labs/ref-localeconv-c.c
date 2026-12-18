#include <stdio.h>
#include <locale.h>
int main(void) {
    if (!(localeconv()->decimal_point[0] == '.')) return 1;
    puts("ok");
    return 0;
}
