#include <ellinika-c/ελληνικά.h>
#include <stdio.h>

ακέραιος κύρια(κενό) {
#ifdef __has_c_attribute
#if __has_c_attribute(maybe_unused)
    [[maybe_unused]] ακέραιος marker = 0;
#endif
#endif
    εμφάνισε_γραμμή("ok");
    επέστρεψε 0;
}
