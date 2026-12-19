#include <stdio.h>
#include <setjmp.h>

int main(void) {
    jmp_buf saved;
    if (setjmp(saved) == 0) {
        longjmp(saved, 1);
    }
    puts("back");
    return 0;
}
