#include <stdio.h>
#include <math.h>

int main(void) {
    puts((math_errhandling & MATH_ERREXCEPT) != 0 ? "yes" : "no");
    return 0;
}
