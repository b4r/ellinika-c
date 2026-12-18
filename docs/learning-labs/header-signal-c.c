#include <signal.h>
#include <stdio.h>
static volatile sig_atomic_t caught=0;
static void handler(int number) { (void)number; caught=1; }
int main(void) { if (signal(SIGINT,handler)==SIG_ERR) return 1; if (raise(SIGINT)) return 1; puts(caught?"handled":"not handled"); return 0; }
