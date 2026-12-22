#include <stdio.h>
#include <limits.h>

int main(void) {
    puts(CHAR_MIN < 0 ? "signed" : "unsigned");
    return 0;
}
