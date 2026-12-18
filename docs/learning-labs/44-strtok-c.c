#include <stdio.h>
#include <string.h>
int main(void) {
    char s[] = "red,blue";
    for (char *p = strtok(s, ","); p; p = strtok(NULL, ","))
        puts(p);
}
