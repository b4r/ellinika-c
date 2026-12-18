#include <wchar.h>
#include <stdio.h>
int main(void) { const wchar_t *text=L"abc"; printf("%zu\n",wcslen(text));return 0; }
