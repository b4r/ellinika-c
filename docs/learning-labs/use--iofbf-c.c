#include <stdio.h>

int main(void) {
    FILE *stream = tmpfile();
    if (!stream) return 1;
    int status = setvbuf(stream, NULL, _IOFBF, BUFSIZ);
    fclose(stream);
    puts(status == 0 ? "ready" : "failed");
    return 0;
}
