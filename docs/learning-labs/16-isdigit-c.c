#include <ctype.h>
#include <stdio.h>
int main(void) {
    printf("%d %d\n", !!isdigit((unsigned char)'8'), !!isdigit((unsigned char)'Q'));
}
