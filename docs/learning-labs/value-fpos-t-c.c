#include <stdio.h>

int main(void) {
    FILE *stream = tmpfile();
    if (!stream) return 1;
    fpos_t position;
    if (fgetpos(stream, &position) || fputs("A", stream) == EOF ||
        fsetpos(stream, &position)) {
        fclose(stream);
        return 1;
    }
    int code = fgetc(stream);
    fclose(stream);
    if (code == EOF) return 1;
    printf("%c\n", code);
    return 0;
}
