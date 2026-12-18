#include <stdio.h>
#include <time.h>
int main(void) {
    time_t now = time(NULL); if (now == (time_t)-1) return 1;
    struct tm *p = gmtime(&now); if (!p) return 1;
    printf("%d\n", p->tm_mon >= 0 && p->tm_mon <= 11);
}
