#include <ellinika-c/ελληνικά.h>
#include <stdckdint.h>
#include <limits.h>
#include <stdio.h>
ακέραιος κύρια(κενό) { ακέραιος result=0; bool overflow=ελεγχόμενη_πρόσθεση(&result,μέγιστος_ακέραιος,1); εμφάνισε("overflow=%d\n",overflow); επέστρεψε 0; }

