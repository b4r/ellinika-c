#include <stdio.h>
#include <wchar.h>

int main(void) {
#if WCHAR_UTF32
    puts("UTF-32");
#else
    puts("not advertised");
#endif
    return 0;
}
