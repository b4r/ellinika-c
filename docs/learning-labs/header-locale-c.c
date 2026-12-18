#include <locale.h>
#include <stdio.h>
int main(void) { if (!setlocale(LC_ALL,"C")) return 1; printf("decimal: %s\n",localeconv()->decimal_point); return 0; }
