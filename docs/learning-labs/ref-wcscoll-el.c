#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
#include <wchar.h>
ακέραιος κύρια(κενό) {
    αν (!(σύγκρινε_ευρύ_κατά_locale(L"a", L"b") < 0)) επέστρεψε 1;
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
