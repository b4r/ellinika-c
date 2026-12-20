#include <stdio.h>
#include <locale.h>

int main(void) {
    const char *value = setlocale(LC_MONETARY, NULL);
    if (!value) return 1;
    puts(value);
    return 0;
}
