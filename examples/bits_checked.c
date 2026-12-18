#include <ellinika-c/ελληνικά.h>

ακέραιος κύρια(κενό)
{
#if defined(__STDC_VERSION_STDBIT_H__) && defined(__STDC_VERSION_STDCKDINT_H__)
    απρόσημος ακέραιος bits = 0x2Du;
    ακέραιος αποτέλεσμα = 0;

    εμφάνισε("ones = %u\n", πλήθος_μονάδων_bit(bits));
    εμφάνισε("width = %u\n", πλάτος_bit(bits));
    λογικός υπερχείλιση = ελεγχόμενη_πρόσθεση(&αποτέλεσμα, 20, 22);
    εμφάνισε("20 + 22 = %d, overflow = %d\n", αποτέλεσμα, (ακέραιος)υπερχείλιση);
#else
    εμφάνισε("Αυτό το παράδειγμα χρειάζεται C23 stdbit.h/stdckdint.h.\n");
#endif
    επέστρεψε 0;
}
