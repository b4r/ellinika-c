#include <stdio.h>
#include <string.h>
int main(void) {
    char word[5];
    memset(word, 'A', 4);
    word[4] = '\0';
    printf("%s\n", word);
}
