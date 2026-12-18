#include <stdio.h>
#include <locale.h>
int main(void) {
    if (!(setlocale(LC_ALL, "C") != NULL)) return 1;
    puts("ok");
    return 0;
}
