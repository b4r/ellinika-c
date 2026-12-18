#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    ακέραιος n = μορφοποίησε_ευρεία_σε_ροή(τυπική_έξοδος, L"%d\n", 42);
    αν (n != 3) επέστρεψε 1;
    επέστρεψε 0;
}
