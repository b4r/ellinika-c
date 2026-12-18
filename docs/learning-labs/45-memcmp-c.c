#include <stdio.h>
#include <string.h>
int main(void) {
    const unsigned char a[] = {1,2}, b[] = {1,3};
    printf("%d\n", memcmp(a,b,sizeof a) < 0);
}
