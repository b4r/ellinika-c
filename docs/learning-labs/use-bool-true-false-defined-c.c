#include <stdio.h>
#include <stdbool.h>

int main(void) {
    puts(__bool_true_false_are_defined == 1 ? "yes" : "no");
    return 0;
}
