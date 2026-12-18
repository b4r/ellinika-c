#include <stddef.h>
#include <stdio.h>
struct record { char tag; int value; };
int main(void) { printf("value offset: %zu\n",offsetof(struct record,value)); return 0; }
