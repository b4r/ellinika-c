#include <stdio.h>
#include <stdlib.h>
int main(void) {
    const char *v = getenv("ELLINIKA_C_TEST_VARIABLE_UNLIKELY_TO_EXIST");
    puts(v ? "set" : "unset");
}
