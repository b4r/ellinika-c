#include <stdio.h>

int main(void) {
    FILE *stream = tmpfile();
    if (!stream) return 1;
    if (fputs("ABC", stream) == EOF ||
        fseek(stream, -1L, SEEK_CUR) != 0) {
        fclose(stream);
        return 1;
    }
    int value = fgetc(stream);
    fclose(stream);
    if (value == EOF) return 1;
    printf("%c\n", value);
    return 0;
}
