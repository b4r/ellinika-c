#include <ctype.h>
#include <stdio.h>
int main(void) { printf("%d %d\n", isspace('\t') != 0, isspace('x') != 0); }
