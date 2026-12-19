#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
ακέραιος κύρια(κενό) {
    ακέραιος v = 0;
    ακέραιος n = διάβασε_μορφοποιημένη_από_ευρεία_ενδιάμεση_μνήμη(L"42", L"%d", &v);
    αν (n != 1 || v != 42) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
