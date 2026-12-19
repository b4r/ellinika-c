#include <stdio.h>
#include <locale.h>

int main(void) {
    struct lconv *data = localeconv();
    puts(data->decimal_point);
    return 0;
}
