#include <stdlib.h>
#include <stdio.h>
int main(void) { int *values=malloc(3*sizeof *values); if(!values)return 1; values[0]=2;values[1]=3;values[2]=5; printf("%d\n",values[0]+values[1]+values[2]); free(values);return 0; }
