#include <stdio.h>
#include <wchar.h>

int main(void) {
#if WCHAR_UTF8
    puts("UTF-8");
#else
    puts("not advertised");
#endif
    return 0;
}
