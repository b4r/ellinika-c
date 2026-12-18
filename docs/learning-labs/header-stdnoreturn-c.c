#include <stdnoreturn.h>
#include <stdlib.h>
noreturn void stop(void) { exit(0); }
int main(void) { stop(); }
