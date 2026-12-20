#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec value;
    int result = timespec_get(&value, TIME_UTC);
    puts(result == TIME_UTC ? "read" : "failed");
    return 0;
}
