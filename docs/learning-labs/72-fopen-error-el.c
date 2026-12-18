#include <ellinika-c/ελληνικά.h>
#include <stdio.h>
ακέραιος κύρια(κενό) {
    ροή_αρχείου *f = άνοιξε_αρχείο("missing-directory/example.txt", "rb");
    αν (f) { κλείσε_αρχείο(f); επέστρεψε 1; }
    εμφάνισε_γραμμή("open failed");
    επέστρεψε 0;
}
