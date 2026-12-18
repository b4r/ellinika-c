#include <stdalign.h>
#include <stdio.h>
int main(void) { printf("alignment: %zu\n",(size_t)alignof(double)); return 0; }
