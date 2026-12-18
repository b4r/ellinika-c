#include <string.h>
#include <stdio.h>
int main(void) { char text[10]="abcd"; memmove(text+1,text,4); text[5]='\0'; printf("%s\n",text); return 0; }
