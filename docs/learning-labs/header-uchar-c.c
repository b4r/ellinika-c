#include <uchar.h>
#include <stdio.h>
int main(void) { char16_t word[]=u"C99"; printf("%zu\n",sizeof word/sizeof word[0]-1);return 0; }
